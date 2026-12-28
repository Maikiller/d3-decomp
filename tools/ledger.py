#!/usr/bin/env python3
"""The ledger (data/matched.csv): validate it, report progress, list what is left.

  ledger.py check               validate the ledger, the source tree and the README numbers
  ledger.py progress [--write]  print the progress table, or update README.md and its charts
  ledger.py todo [--min N] [--max N] [--group G] [--limit N]
"""
import argparse
import csv
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(Path(__file__).resolve().parent))
import chart  # noqa: E402
from compiler import valid_flags  # noqa: E402

LEDGER = ROOT / "data" / "matched.csv"
FUNCTIONS = ROOT / "data" / "functions.csv"
MATCHED = ROOT / "src" / "matched"
NONMATCHING = ROOT / "src" / "nonmatching"
README = ROOT / "README.md"
IMAGES = {t: ROOT / "docs" / "img" / f"progress-{t}.svg" for t in chart.THEMES}
COLUMNS = ["va", "name", "size", "proof", "refs", "flags"]
REFS = {"none", "proven", "derived"}
BEGIN, END = "<!-- progress:begin -->", "<!-- progress:end -->"
FORBIDDEN = {".exe", ".dll", ".obj", ".bin", ".lib", ".pdb", ".protobin", ".rdc", ".idb", ".i64", ".gpr"}


def load():
    with LEDGER.open(newline="") as f:
        reader = csv.DictReader(f)
        if reader.fieldnames != COLUMNS:
            raise SystemExit(f"{LEDGER.name}: columns must be {','.join(COLUMNS)}")
        return list(reader)


def save(rows):
    rows = sorted(rows, key=lambda r: int(r["va"], 16))
    with LEDGER.open("w", newline="") as f:
        writer = csv.DictWriter(f, COLUMNS, lineterminator="\n")
        writer.writeheader()
        writer.writerows(rows)


def functions():
    with FUNCTIONS.open(newline="") as f:
        return list(csv.DictReader(f))


def progress(rows):
    known = functions()
    total, total_bytes = len(known), sum(int(f["size"]) for f in known)
    exact = [r for r in rows if r["proof"] == "exact"]
    size = sum(int(r["size"]) for r in exact)
    other = {k: sum(r["proof"] == k for r in rows) for k in ("scaffold", "struct")}
    by_refs = {k: sum(r["refs"] == k for r in exact) for k in REFS}
    return "\n".join([
        "| Metric | Value |", "|---|---:|",
        f"| Known functions | {total:,} |",
        f"| **Byte-identical functions (`exact`)** | **{len(exact):,} ({len(exact) / total:.1%})** |",
        f"| Code bytes in those functions | {size:,} ({size / total_bytes:.1%}) |",
        f"| … with no external reference | {by_refs['none']:,} |",
        f"| … with every reference proven | {by_refs['proven']:,} |",
        f"| … with some address read from the original (`derived`) | {by_refs['derived']:,} |",
        f"| Same bytes, but with invented code around them (`scaffold`, not counted) | {other['scaffold']:,} |",
        f"| Same code, wrong reference (`struct`, not counted) | {other['struct']:,} |"])


def check(rows):
    errors, previous = [], 0
    known = {int(f["va"], 16) for f in functions()}
    for line, r in enumerate(rows, 2):
        where = f"{LEDGER.name}:{line}"
        if None in r or None in r.values():
            errors.append(f"{where}: wrong number of columns")
            continue
        if not re.fullmatch(r"0x1[0-9a-f]{8}", r["va"]):
            errors.append(f"{where}: bad address {r['va']!r}")
            continue
        va = int(r["va"], 16)
        if va <= previous:
            errors.append(f"{where}: rows must be sorted by address, without duplicates")
        previous = va
        if va not in known:
            errors.append(f"{where}: {r['va']} is not in {FUNCTIONS.name}")
        if r["name"] != f"sub_{va:x}":
            errors.append(f"{where}: name must be sub_{va:x}")
        if not re.fullmatch(r"[1-9]\d*", r["size"]):
            errors.append(f"{where}: bad size {r['size']!r}")
        if r["proof"] not in ("exact", "scaffold", "struct") or (r["refs"] in REFS) != (r["proof"] == "exact"):
            errors.append(f"{where}: bad proof/refs {r['proof']!r}/{r['refs']!r}")
        if not valid_flags(r["flags"]):
            errors.append(f"{where}: bad flags {r['flags']!r}")
    listed = {r["name"] for r in rows}
    matched, pending = ({p.name[:-2] for p in d.glob("*.c")} for d in (MATCHED, NONMATCHING))
    errors += [f"{n}: in the ledger but not in src/matched/" for n in sorted(listed - matched)]
    errors += [f"{n}: in src/matched/ but not in the ledger (use src/nonmatching/)" for n in sorted(matched - listed)]
    errors += [f"{n}: in both src/matched/ and src/nonmatching/" for n in sorted(matched & pending)]
    tracked = subprocess.run(["git", "ls-files"], cwd=ROOT, capture_output=True, text=True).stdout.split("\n")
    errors += [f"{p}: binary files must not be committed" for p in tracked if Path(p).suffix.lower() in FORBIDDEN]
    if f"{BEGIN}\n{progress(rows)}\n{END}" not in README.read_text(encoding="utf-8"):
        errors.append("README.md: progress is out of date, run tools/ledger.py progress --write")
    elif not errors:
        for theme, path in IMAGES.items():
            if not path.exists() or path.read_text(encoding="utf-8") != chart.render(functions(), rows, theme):
                errors.append(f"{path.name}: out of date, run tools/ledger.py progress --write")
    return errors


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="command", required=True)
    sub.add_parser("check")
    sub.add_parser("progress").add_argument("--write", action="store_true")
    todo = sub.add_parser("todo")
    todo.add_argument("--min", type=int, default=1)
    todo.add_argument("--max", type=int, default=1 << 30)
    todo.add_argument("--group", help="unknown, game, library, generated or shared")
    todo.add_argument("--limit", type=int, default=50)
    a = ap.parse_args()
    rows = load()
    if a.command == "check":
        errors = check(rows)
        print("\n".join(errors[:50]) or f"ok: {len(rows)} entries")
        return 1 if errors else 0
    if a.command == "progress":
        table = progress(rows)
        if a.write:
            text = README.read_text(encoding="utf-8")
            head, rest = text.split(BEGIN)
            README.write_text(f"{head}{BEGIN}\n{table}\n{END}{rest.split(END)[1]}", encoding="utf-8")
            for theme, path in IMAGES.items():
                path.parent.mkdir(exist_ok=True)
                path.write_text(chart.render(functions(), rows, theme), encoding="utf-8")
        else:
            print(table)
        return 0
    done = {r["va"] for r in rows if r["proof"] == "exact"}
    left = [f for f in functions() if f["va"] not in done and a.min <= int(f["size"]) <= a.max
            and a.group in (None, f["group"])]
    left.sort(key=lambda f: int(f["size"]))
    for f in left[:a.limit]:
        attempt = "attempt in src/nonmatching" if (NONMATCHING / f"sub_{int(f['va'], 16):x}.c").exists() else ""
        print(f"{f['va']}  {f['size']:>6}  {f['group']:<10} {f['name']}  {attempt}".rstrip())
    print(f"{len(left)} functions left with these filters", file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main())
