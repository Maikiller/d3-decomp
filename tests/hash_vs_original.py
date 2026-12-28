#!/usr/bin/env python3
"""Differential of the name hashes: runs the REAL exe functions on Unicorn and
compares them with ours (hash_cli).

  0x14017da10  hash_nome            (mode "plain")
  0x140189aa0  hash_nome_minusculo  (mode "min")

Without D3_EXE or without Unicorn, exits 77 (ctest marks SKIPPED). Any difference is a failure.

Usage: hash_vs_original.py <caminho_hash_cli>
Env:  D3_EXE = Diablo III64.exe (SHA 753d5f79...).
"""
import os
import random
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

EXE = os.environ.get("D3_EXE")
FUNCS = {"plain": 0x14017DA10, "min": 0x140189AA0}
SKIP = 77


def inputs():
    casos = []
    casos.append(b"")                                   # empty
    for b in range(1, 256):                             # 1 character, all 255 values
        casos.append(bytes([b]))
    for ch in b"@AZ[`az{":                              # case edges
        casos.append(bytes([ch]))
    casos.append(b"HP_leftWeapon")
    casos.append(b"HP_rightWeapon")
    casos.append(b"The quick brown Fox 123 !@#")        # long mixed text
    casos.append(bytes(range(0x80, 0x100)))             # bytes >= 0x80
    rnd = random.Random(20261222)
    for _ in range(300):                                # random (no 0x00 in the middle)
        n = rnd.randint(1, 40)
        casos.append(bytes(rnd.randint(1, 255) for _ in range(n)))
    return casos


def main():
    if not EXE or not os.path.exists(EXE):
        print("D3_EXE ausente — PULADO"); sys.exit(SKIP)
    if len(sys.argv) < 2:
        print("uso: hash_vs_original.py <hash_cli>"); sys.exit(1)
    hash_cli = sys.argv[1]
    try:
        from rea_emu import Emu
        emu = Emu(EXE)
    except Exception as e:
        print(f"Unicorn/exe indisponivel — PULADO ({e})"); sys.exit(SKIP)

    casos = inputs()

    # OURS, in batch: one "mode hex" line per case and per mode.
    linhas = []
    for modo in ("plain", "min"):
        for d in casos:
            linhas.append(f"{modo} {d.hex()}")
    out = subprocess.run([hash_cli], input="\n".join(linhas) + "\n",
                         capture_output=True, text=True, check=True)
    nossos = [int(x, 16) for x in out.stdout.split()]

    falhas = 0
    k = 0
    for modo in ("plain", "min"):
        func = FUNCS[modo]
        for d in casos:
            meu = nossos[k]; k += 1
            emu.uc.mem_write(Emu.SCRATCH, d + b"\0")
            orig = emu.call(func, rcx=Emu.SCRATCH, ret="eax")
            if orig != meu:
                falhas += 1
                if falhas <= 12:
                    print(f"DIFERE {modo} {d!r} original={orig:08x} nossa={meu:08x}")
    total = len(casos) * 2
    if falhas:
        print(f"hash_vs_original: {falhas}/{total} DIFEREM"); sys.exit(1)
    print(f"hash_vs_original: OK ({total} casos batem com as funcoes reais)")


if __name__ == "__main__":
    main()
