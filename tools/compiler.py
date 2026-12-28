"""Batch compilation with the original MSVC, on this machine (Windows) or over SSH."""
import os
import re
import shlex
import subprocess
import tarfile
import tempfile
import uuid
from collections import defaultdict
from pathlib import Path

CL_VERSION = "19.42.34435"
BATCH = 500
# The ledger comes from pull requests and its flags end up in a batch file: accept only
# plain compiler switches, nothing that cmd.exe could interpret.
FLAG = re.compile(r"/(?![Ff])[A-Za-z][A-Za-z0-9:+_.-]*|/fp:[a-z]+|/favor:[A-Za-z0-9]+")


class CompilerError(RuntimeError):
    pass


def valid_flags(flags):
    return bool(flags.strip()) and all(FLAG.fullmatch(f) for f in flags.split())


def _env(name, hint):
    value = os.environ.get(name)
    if not value:
        raise CompilerError(f"set {name} ({hint}); see docs/MATCHING.md")
    if any(c in value for c in '"%&|<>^\n'):
        raise CompilerError(f"{name} has characters that are not allowed")
    return value


def _script(jobs):
    msvc = _env("D3_MSVC", r"toolset folder, e.g. C:\...\VC\Tools\MSVC\14.42.34433")
    sdk = _env("D3_WINSDK", r"SDK include folder, e.g. C:\...\Windows Kits\10\Include\10.0.22621.0")
    lines = ["@echo off", 'cd /d "%~dp0"',
             f'set "INCLUDE={msvc}\\include;{sdk}\\ucrt;{sdk}\\shared;{sdk}\\um"',
             f'set "CL_EXE={msvc}\\bin\\Hostx64\\x64\\cl.exe"',
             '"%CL_EXE%" 2>&1 | findstr /c:"Version"']
    for name, flags in jobs:
        lines += [f"mkdir obj\\{name} 2>nul",
                  f'"%CL_EXE%" /nologo /MP{os.environ.get("D3_JOBS", "4")} /c {flags} /Foobj\\{name}\\ @{name}.rsp >>log.txt 2>&1']
    return "\r\n".join(lines + ["exit /b 0", ""])


def _run(cmd, **kw):
    p = subprocess.run(cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, errors="replace", **kw)
    return p.returncode, p.stdout


def _remote(work):
    host = os.environ["D3_BUILD_HOST"]
    base = _env("D3_BUILD_DIR", r"scratch folder on the build host, e.g. C:\d3build").rstrip("\\/")
    ssh = shlex.split(os.environ.get("D3_SSH", "ssh"))
    scp = shlex.split(os.environ.get("D3_SCP", "scp"))
    job = f"{base}\\d3match-{uuid.uuid4().hex[:12]}"
    posix = job.replace("\\", "/")

    def remote(command, check=True):
        code, out = _run([*ssh, host, f'cmd /c "{command}"'], stdin=subprocess.DEVNULL)
        if check and code:
            raise CompilerError(f"remote command failed ({code}): {out.strip()[-500:]}")
        return out

    def copy(src, dst):
        code, out = _run([*scp, "-q", str(src), str(dst)], stdin=subprocess.DEVNULL)
        if code:
            raise CompilerError(f"scp failed: {out.strip()[-500:]}")

    with tarfile.open(work / "in.tgz", "w:gz") as tar:
        for item in sorted(work.iterdir()):
            if item.name != "in.tgz":
                tar.add(item, item.name)
    remote(f"mkdir {job}")
    try:
        copy(work / "in.tgz", f"{host}:{posix}/in.tgz")
        out = remote(f"cd /d {job} && tar -xzf in.tgz && call run.bat && tar -czf out.tgz obj log.txt")
        copy(f"{host}:{posix}/out.tgz", work / "out.tgz")
    finally:
        remote(f"rmdir /s /q {job}", check=False)
    with tarfile.open(work / "out.tgz") as tar:
        tar.extractall(work, filter="data")
    return out


def compile_all(items):
    """items: iterable of (key, source path, flags). Returns ({key: obj bytes}, compiler log)."""
    groups = defaultdict(list)
    for key, source, flags in items:
        if not valid_flags(flags):
            raise CompilerError(f"{source}: invalid flags {flags!r}")
        groups[" ".join(flags.split())].append((key, Path(source)))
    objects = {}
    with tempfile.TemporaryDirectory(prefix="d3match-") as tmp:
        work = Path(tmp)
        (work / "src").mkdir()
        (work / "log.txt").touch()
        jobs, where = [], {}
        for flags, members in groups.items():
            for start in range(0, len(members), BATCH):
                name = f"b{len(jobs)}"
                jobs.append((name, flags))
                listing = []
                for n, (key, source) in enumerate(members[start:start + BATCH]):
                    unit = f"{name}_{n}"
                    (work / "src" / f"{unit}.c").write_bytes(source.read_bytes())
                    listing.append(f"src\\{unit}.c")
                    where[key] = work / "obj" / name / f"{unit}.obj"
                (work / f"{name}.rsp").write_text("\n".join(listing))
        (work / "obj").mkdir()
        (work / "run.bat").write_text(_script(jobs), newline="")
        if os.environ.get("D3_BUILD_HOST"):
            out = _remote(work)
        elif os.name == "nt":
            _, out = _run(["cmd", "/c", str(work / "run.bat")])
        else:
            raise CompilerError("MSVC needs Windows: set D3_BUILD_HOST to use a build host over SSH")
        if CL_VERSION not in out:
            raise CompilerError(f"expected cl {CL_VERSION}, got: {out.strip()[:300] or 'no output'}")
        for key, path in where.items():
            if path.exists():
                objects[key] = path.read_bytes()
        return objects, (work / "log.txt").read_text(errors="replace")
