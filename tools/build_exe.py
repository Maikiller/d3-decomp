#!/usr/bin/env python3
"""Rebuild the executable, taking every `exact` function from OUR compiled code.

Run `match.py verify` first: it writes the linked bytes of our objects to build/matched/.
Those regions are blanked in a copy of the original before our bytes go in, so a missing or
wrong function cannot go unnoticed. Everything else (data, resources and the functions not
matched yet) still comes from the original.
"""
import hashlib
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import ledger  # noqa: E402
from binfmt import Image  # noqa: E402
from match import OUT, SHA256, load_exe  # noqa: E402


def rebuild(original, rows, read):
    """Return (image, functions injected, bytes injected). `read(name)` gives our bytes."""
    image, output = Image(original), bytearray(original)
    owner, total = {}, 0
    for r in rows:
        size, start = int(r["size"]), image.offset(int(r["va"], 16), int(r["size"]))
        if start is None:
            raise ValueError(f"{r['name']}: outside the executable")
        for i in range(start, start + size):
            if owner.setdefault(i, r["name"]) != r["name"]:
                raise ValueError(f"{r['name']} overlaps {owner[i]}")
        output[start:start + size] = b"\xcc" * size
    for r in rows:
        code, start = read(r["name"]), image.offset(int(r["va"], 16), int(r["size"]))
        if len(code) != int(r["size"]):
            raise ValueError(f"{r['name']}: {len(code)} bytes, the ledger says {r['size']}")
        output[start:start + len(code)] = code
        total += len(code)
    return bytes(output), len(rows), total


def main():
    rows = [r for r in ledger.load() if r["proof"] == "exact"]
    missing = [r["name"] for r in rows if not (OUT / f"{r['name']}.bin").exists()]
    if missing:
        raise SystemExit(f"{len(missing)} functions missing from {OUT}: run tools/match.py verify first")
    try:
        output, count, size = rebuild(load_exe(), rows, lambda n: (OUT / f"{n}.bin").read_bytes())
    except ValueError as e:
        raise SystemExit(str(e))
    target = ledger.ROOT / "build" / "D3_280_x64.exe"
    target.write_bytes(output)
    same = hashlib.sha256(output).hexdigest() == SHA256
    print(f"{count} functions, {size} bytes from our code")
    print("byte-identical" if same else "DIFFERENT from the original")
    return 0 if same else 1


if __name__ == "__main__":
    sys.exit(main())
