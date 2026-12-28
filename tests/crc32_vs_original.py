#!/usr/bin/env python3
"""CRC-32 differential: runs the REAL function 0x140c24b70 on Unicorn (via rea_emu)
and compares it with ours (crc_cli).

Without D3_EXE or without Unicorn, exits 77 (ctest marks SKIPPED).

Usage: crc32_vs_original.py <caminho_crc_cli>
Env:  D3_EXE = Diablo III64.exe (SHA 753d5f79...).
"""
import os
import random
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

EXE = os.environ.get("D3_EXE")
CRC_FUNC = 0x140C24B70
SKIP = 77


def main():
    if not EXE or not os.path.exists(EXE):
        print("D3_EXE ausente — PULADO"); sys.exit(SKIP)
    if len(sys.argv) < 2:
        print("uso: crc32_vs_original.py <crc_cli>"); sys.exit(1)
    crc_cli = sys.argv[1]
    try:
        from rea_emu import Emu
        emu = Emu(EXE)
    except Exception as e:
        print(f"Unicorn/exe indisponivel — PULADO ({e})"); sys.exit(SKIP)

    rnd = random.Random(20261222)
    casos = []
    for n in range(0, 101):
        casos.append((rnd.getrandbits(32), bytes(rnd.getrandbits(8) for _ in range(n))))
    for n in (255, 256, 257, 1024, 4096, 65535):
        casos.append((rnd.getrandbits(32), bytes(rnd.getrandbits(8) for _ in range(n))))
    for seed in (0, 0xFFFFFFFF, 0x12345678):
        casos.append((seed, b"123456789"))

    entrada = "".join(f"{s:08x} {d.hex()}\n" for s, d in casos)
    nosso = subprocess.run([crc_cli], input=entrada, capture_output=True, text=True, check=True)
    nossos = [int(x, 16) for x in nosso.stdout.split()]

    falhas = 0
    for (s, d), meu in zip(casos, nossos):
        if d:
            emu.uc.mem_write(Emu.SCRATCH, d)
        orig = emu.call(CRC_FUNC, rcx=s, rdx=Emu.SCRATCH, r8=len(d), ret="eax")
        if orig != meu:
            falhas += 1
            if falhas <= 10:
                print(f"DIFERE seed={s:08x} len={len(d)} original={orig:08x} nossa={meu:08x}")
    total = len(casos)
    if falhas:
        print(f"crc32_vs_original: {falhas}/{total} DIFEREM"); sys.exit(1)
    print(f"crc32_vs_original: OK ({total} casos batem com a funcao real)")


if __name__ == "__main__":
    main()
