import struct, sys, capstone
d = open("D3_280_x64.exe", "rb").read()
IB = 0x140000000
pe = struct.unpack_from("<I", d, 0x3c)[0]
ns, so = struct.unpack_from("<H", d, pe+6)[0], struct.unpack_from("<H", d, pe+20)[0]
SEC = [struct.unpack_from("<IIII", d, pe+24+so+40*i+8) for i in range(ns)]
def rb(a, n):
    for vs, va, rs, rp in SEC:
        if IB+va <= a < IB+va+rs: return d[rp+a-IB-va:rp+a-IB-va+n]
    raise ValueError(hex(a))
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
rows, globs = [], set()
for op in range(1, 0x231):
    a = IB + struct.unpack("<I", rb(0x1408a8894 + 4*rb(0x1408a8c60+op-1, 1)[0], 4))[0]
    if a == 0x1408a888e: rows.append((0, 0, 0)); continue
    seq = []
    while True:
        i = next(md.disasm(rb(a, 16), a))
        if i.mnemonic == "jmp": a = int(i.op_str, 16); continue
        seq.append(i); a += i.size
        if i.mnemonic == "ret": break
    s = [f"{i.mnemonic} {i.op_str}" for i in seq]
    # exact shape of the case; any deviation aborts the generation
    assert len(s) == 7 and s[0].startswith("mov rax, qword ptr [rip") and s[1] == "mov qword ptr [rdx], rax", (op, s)
    assert s[2].startswith("lea rax, [rip") and s[3].startswith("mov dword ptr [r8], ") and s[4] == "mov qword ptr [r9], rax" and s[5] == "mov eax, 1", (op, s)
    rip = lambda i: i.address + i.size + int(i.op_str.split("rip + ")[1].rstrip("]"), 16)
    assert rip(seq[2]) == 0x140fc6ead
    g = rip(seq[0]); globs.add(g)
    obj = struct.unpack("<Q", rb(g, 8))[0]
    tam = int(s[3].split(", ")[1], 0)
    assert 0 < tam <= 0xffff and IB < obj < IB + 2**32
    rows.append((obj - IB, tam, g))
assert rb(0x140fc6ead, 1) == b"\0"
# direct writes (mov [rip+x], r64) to the type globals in .text
vs, va, rs, rp = SEC[0]
t = d[rp:rp+rs]; w = []
for i in range(len(t)-7):
    if t[i] in (0x48, 0x4c) and t[i+1] == 0x89 and t[i+2] & 0xc7 == 5:
        if IB+va+i+7+struct.unpack_from("<i", t, i+3)[0] in globs: w.append(hex(IB+va+i))
inval = [n+1 for n, r in enumerate(rows) if not r[0]]
print("com tipo", len(rows)-len(inval), "sem", len(inval), "globais", len(globs), "escritas", w[:10], file=sys.stderr)
out = [f"{{0x{o:07x}, 0x{t:04x}}}," for o, t, _ in rows]
print("\n".join("    " + " ".join(out[i:i+5]) for i in range(0, len(out), 5)))
