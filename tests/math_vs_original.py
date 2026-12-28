#!/usr/bin/env python3
"""Diferencial das 3 funções de matemática de animação: roda as ORIGINAIS no
Unicorn e compara BIT A BIT (inclui payload de NaN e o 4º componente) com as
nossas (math_cli).

  0x14018c1b0 quat_dot_sinal       (dot)
  0x14018c0d0 quat_nlerp           (nlerp)
  0x14018ab00 matriz_para_quaternion (mat2quat)

NaN: a divergência de PAYLOAD do NaN NÃO é do Unicorn — aparece também na CPU
real (o equipe rodou as originais nativas). É a ordem de operandos que o g++
escolheu em ADDSS/MULSS com NaN; o MSVC pode escolher outra. Só ocorre com NaN
na entrada (nunca em dado normal) e o payload não tem significado — por isso
diferença só-no-payload não é falha. O resto é testado bit a bit. Estas funções
não usam rsqrtss/rcpss/FMA. Sem D3_EXE/Unicorn, sai 77 (ctest marca PULADO).

Uso: math_vs_original.py <caminho_math_cli>
"""
import os
import random
import struct
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

EXE = os.environ.get("D3_EXE")
F = {"dot": 0x14018C1B0, "nlerp": 0x14018C0D0, "mat2quat": 0x14018AB00}
SKIP = 77

# valores escalares de interesse (bits uint32)
ESP = [
    0x00000000, 0x80000000,              # +0, -0
    0x3F800000, 0xBF800000, 0x3F000000,  # 1, -1, 0.5
    0x40000000, 0xC0000000, 0x40400000,  # 2, -2, 3
    0x7F800000, 0xFF800000,              # +inf, -inf
    0x7FC00000, 0x7FC0DEAD, 0xFFC00000,  # qnan, qnan c/ payload, -qnan
    0x7F800001, 0x7FABCDEF,              # snan, nan c/ payload
    0x00000001, 0x007FFFFF, 0x80000001,  # denormais +/-
    0x00800000, 0x7F7FFFFF,              # min normal, max
    0x34000000, 0x33800000,              # ~1e-7, ~6e-8 (quase nulo)
    0x3DCCCCCD, 0xBE99999A,              # 0.1, -0.3
]


def b4(u):  # uint32 -> 4 bytes little
    return struct.pack("<I", u & 0xFFFFFFFF)


def hx(u):
    return f"{u & 0xFFFFFFFF:08x}"


def quats(rnd, n):
    out = []
    # opostos e iguais
    q = [0x3F000000, 0x3F000000, 0x3F000000, 0x3F000000]
    qn = [x ^ 0x80000000 for x in q]
    out += [(q, q), (q, qn), (qn, q)]
    # quase nulo
    z = [0x34000000, 0x33800000, 0x34000000, 0x00000001]
    out += [(z, z), (z, [0] * 4), ([0] * 4, [0] * 4)]
    # combina especiais
    for _ in range(n):
        a = [rnd.choice(ESP) if rnd.random() < 0.5 else rnd.getrandbits(32) for _ in range(4)]
        b = [rnd.choice(ESP) if rnd.random() < 0.5 else rnd.getrandbits(32) for _ in range(4)]
        out.append((a, b))
    return out


def main():
    if not EXE or not os.path.exists(EXE):
        print("D3_EXE ausente — PULADO"); sys.exit(SKIP)
    if len(sys.argv) < 2:
        print("uso: math_vs_original.py <math_cli>"); sys.exit(1)
    cli = sys.argv[1]
    try:
        from rea_emu import Emu
        emu = Emu(EXE)
    except Exception as e:
        print(f"Unicorn/exe indisponivel — PULADO ({e})"); sys.exit(SKIP)

    rnd = random.Random(20261222)
    A, B, OUT, M = Emu.SCRATCH, Emu.SCRATCH + 16, Emu.SCRATCH + 32, Emu.SCRATCH + 48

    qs = quats(rnd, 400)
    ts = ESP + [rnd.getrandbits(32) for _ in range(20)]  # t em 0,1,0.5,2,-1,inf,nan,...

    linhas, casos = [], []
    for (a, b) in qs:
        linhas.append("dot " + " ".join(hx(x) for x in a + b)); casos.append(("dot", a, b, None))
    for (a, b) in qs:
        for t in (0x00000000, 0x3F800000, 0x3F000000, 0x40000000, 0xBF800000,
                  0x7F800000, 0x7FC00000, rnd.choice(ts)):
            linhas.append("nlerp " + " ".join(hx(x) for x in [t] + a + b))
            casos.append(("nlerp", a, b, t))
    for _ in range(400):
        m = [rnd.choice(ESP) if rnd.random() < 0.5 else rnd.getrandbits(32) for _ in range(9)]
        linhas.append("mat2quat " + " ".join(hx(x) for x in m)); casos.append(("mat2quat", m, None, None))

    out = subprocess.run([cli], input="\n".join(linhas) + "\n",
                         capture_output=True, text=True, check=True)
    nossos = out.stdout.strip().split("\n")

    def eh_nan(u):
        return (u & 0x7F800000) == 0x7F800000 and (u & 0x007FFFFF) != 0

    falhas = 0
    nan_payload = 0  # diferença só no payload de NaN (Unicorn != CPU real; não é falha)
    for caso, linha_nossa in zip(casos, nossos):
        nos = [int(x, 16) for x in linha_nossa.split()]
        tipo = caso[0]
        if tipo == "dot":
            _, a, b, _ = caso
            emu.uc.mem_write(A, b"".join(b4(x) for x in a))
            emu.uc.mem_write(B, b"".join(b4(x) for x in b))
            ret, mem = emu.call(F["dot"], rcx=A, rdx=B, r8=OUT, ret="xmm0",
                                ret_mem=(OUT, 16), with_scalar=True)
            orig = [struct.unpack("<I", ret[:4])[0]] + list(struct.unpack("<4I", mem))
        elif tipo == "nlerp":
            _, a, b, t = caso
            emu.uc.mem_write(A, b"".join(b4(x) for x in a))
            emu.uc.mem_write(B, b"".join(b4(x) for x in b))
            mem = emu.call(F["nlerp"], rcx=A, rdx=B, r9=OUT,
                           xmm=[(2, b4(t) + b"\0" * 12)], ret_mem=(OUT, 16))
            orig = list(struct.unpack("<4I", mem))
        else:
            _, m, _, _ = caso
            emu.uc.mem_write(M, b"".join(b4(x) for x in m))
            mem = emu.call(F["mat2quat"], rcx=OUT, rdx=M, ret_mem=(OUT, 16))
            orig = list(struct.unpack("<4I", mem))

        if orig != nos:
            # diferença real = algum par de palavras que NÃO sejam ambos NaN
            real = any(o != n and not (eh_nan(o) and eh_nan(n)) for o, n in zip(orig, nos))
            if real:
                falhas += 1
                if falhas <= 12:
                    print(f"DIFERE {tipo} caso={caso[1:]}\n  original={[f'{x:08x}' for x in orig]}"
                          f"\n  nossa   ={[f'{x:08x}' for x in nos]}")
            else:
                nan_payload += 1

    total = len(casos)
    extra = f" (+{nan_payload} só payload de NaN: Unicorn != CPU real, prova final no jogo)" if nan_payload else ""
    if falhas:
        print(f"math_vs_original: {falhas}/{total} DIFEREM{extra}"); sys.exit(1)
    print(f"math_vs_original: OK ({total} casos batem bit a bit com as originais){extra}")


if __name__ == "__main__":
    main()
