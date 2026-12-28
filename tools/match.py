#!/usr/bin/env python3
"""Compile functions with the original compiler and compare them, byte by byte, with the game.

  match.py try 0x140001000 [--flags "/O2 /GS-"] [--size N] [--source file.c] [--save]
  match.py verify [0x140001000 ...]     recompile the ledger (all of it by default)

The executable is read from $D3_EXE (default: D3_280_x64.exe at the repository root).
See docs/MATCHING.md for the compiler settings.
"""
import argparse
import hashlib
import os
import sys
from collections import Counter
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import ledger  # noqa: E402
from binfmt import Image, compare  # noqa: E402
from compiler import CompilerError, compile_all  # noqa: E402

SHA256 = "753d5f79d12b035b7268fdb255b5b2502ec858d149b6ebb62969a6e92dd23cc4"
OUT = ledger.ROOT / "build" / "matched"
_image = None


def load_exe():
    path = Path(os.environ.get("D3_EXE") or ledger.ROOT / "D3_280_x64.exe")
    try:
        data = path.read_bytes()
    except OSError as e:
        raise SystemExit(f"cannot read the game executable: {e}")
    if hashlib.sha256(data).hexdigest() != SHA256:
        raise SystemExit(f"{path}: not the supported 2.8.0 x64 executable (wrong SHA-256)")
    return data


def _init(data):
    global _image
    _image = Image(data)


def _compare(job):
    name, obj, va, size = job
    return name, compare(obj, va, size, _image)


def cmd_try(a):
    va = int(a.va, 16)
    name = f"sub_{va:x}"
    rows = ledger.load()
    entry = next((r for r in rows if r["name"] == name), {})
    known = next((f for f in ledger.functions() if int(f["va"], 16) == va), {})
    size = a.size or int(entry.get("size") or known.get("size") or 0)
    if not size:
        raise SystemExit(f"{a.va} is not in data/functions.csv: pass --size")
    source = Path(a.source) if a.source else next(
        (p for p in (ledger.NONMATCHING / f"{name}.c", ledger.MATCHED / f"{name}.c") if p.exists()), None)
    if source is None:
        raise SystemExit(f"no source: create src/nonmatching/{name}.c or pass --source")
    flags = a.flags or entry.get("flags") or "/O2 /GS-"
    image = Image(load_exe())
    objects, log = compile_all([(name, source, flags)])
    if name not in objects:
        print(log.strip())
        return 1
    result = compare(objects[name], va, size, image)
    print(" ".join(filter(None, [result.proof.upper(), f"{va:#x}", f"{size} bytes", result.refs and f"refs={result.refs}", result.detail])))
    if result.proof == "nomatch":
        return 1
    if a.save:
        target = ledger.MATCHED / f"{name}.c"
        text = source.read_bytes()
        target.write_bytes(text)
        (ledger.NONMATCHING / f"{name}.c").unlink(missing_ok=True)
        ledger.save([r for r in rows if r["name"] != name] + [dict(
            va=f"{va:#x}", name=name, size=size, proof=result.proof, refs=result.refs, flags=flags)])
        print(f"saved: {target.relative_to(ledger.ROOT)} and data/matched.csv")
    return 0 if result.proof == "exact" else 1


def cmd_verify(a):
    wanted = {int(v, 16) for v in a.va}
    rows = [r for r in ledger.load() if not wanted or int(r["va"], 16) in wanted]
    if not rows or (wanted and len(rows) != len(wanted)):
        raise SystemExit("some of the addresses are not in the ledger")
    data = load_exe()
    objects, log = compile_all([(r["name"], ledger.MATCHED / f"{r['name']}.c", r["flags"]) for r in rows])
    jobs = [(r["name"], objects[r["name"]], int(r["va"], 16), int(r["size"])) for r in rows if r["name"] in objects]
    OUT.mkdir(parents=True, exist_ok=True)
    with ProcessPoolExecutor(min(8, os.cpu_count() or 1), initializer=_init, initargs=(data,)) as pool:
        results = dict(pool.map(_compare, jobs, chunksize=64))
    counts, bad = Counter(), []
    for r in rows:
        result = results.get(r["name"])
        found = (result.proof, result.refs) if result else ("does not compile", "")
        counts[" ".join(found).strip()] += 1
        output = OUT / f"{r['name']}.bin"
        output.unlink(missing_ok=True)
        if result and result.proof == "exact":
            output.write_bytes(result.linked)  # bytes from our object, not from the game
        if found != (r["proof"], r["refs"]):
            bad.append(f"{r['va']}: ledger says {r['proof']} {r['refs']}, got {' '.join(found)} {result.detail if result else ''}".rstrip())
    print("\n".join(bad[:50]))
    print(", ".join(f"{k}: {n}" for k, n in counts.most_common()), f"| {len(bad)} disagree with the ledger")
    if len(objects) < len(rows):
        print("compiler errors:", *[x for x in log.splitlines() if "error" in x][:10], sep="\n  ")
    return 1 if bad else 0


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="command", required=True)
    one = sub.add_parser("try", help="compile and compare one function")
    one.add_argument("va")
    one.add_argument("--flags")
    one.add_argument("--size", type=int)
    one.add_argument("--source")
    one.add_argument("--save", action="store_true", help="on a match, move the source to src/matched and update the ledger")
    sub.add_parser("verify", help="recompile and check ledger entries").add_argument("va", nargs="*")
    a = ap.parse_args()
    try:
        return {"try": cmd_try, "verify": cmd_verify}[a.command](a)
    except CompilerError as e:
        raise SystemExit(str(e))


if __name__ == "__main__":
    sys.exit(main())
