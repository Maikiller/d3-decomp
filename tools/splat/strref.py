#!/usr/bin/env python3
# Fase 3b: mapa VA-funcao -> strings referenciadas (assert/.cpp/format) + imports.
# Uma passada linear de disassembly do .text, atribuindo refs rip->.rdata/.data
# a funcao-pai (por range pdata ordenado). Saida: /tmp/d3/strref.csv
import struct, re, csv, bisect, capstone, sys

EXE = 'D3_280_x64.exe'
IB = 0x140000000
b = open(EXE, 'rb').read()
e = struct.unpack_from('<I', b, 0x3c)[0]
nsec = struct.unpack_from('<H', b, e + 6)[0]
opt = e + 24
secoff = opt + struct.unpack_from('<H', b, e + 20)[0]
secs = []
for i in range(nsec):
    o = secoff + i * 40
    name = b[o:o+8].rstrip(b'\x00').decode('latin1')
    vs, va, rs, rp = struct.unpack_from('<IIII', b, o + 8)
    secs.append((name, va, vs, rp, rs))

def sec_of(rva):
    for name, va, vs, rp, rs in secs:
        if va <= rva < va + max(vs, rs):
            return name, rp + (rva - va)
    return None, None

def file_off(rva):
    _, o = sec_of(rva)
    return o

# strings ASCII em secoes de dados (>=4 chars imprimiveis, termina em NUL)
STR = {}  # rva -> str
for name, va, vs, rp, rs in secs:
    if name not in ('.rdata', '.data'):
        continue
    data = b[rp:rp + max(vs, rs)]
    for m in re.finditer(rb'[\x20-\x7e]{4,}\x00', data):
        s = m.group()[:-1].decode('latin1')
        STR[IB + va + m.start()] = s

# imports (IAT): rva do slot -> nome
IMP = {}
dd = opt + 112  # data directory
imp_rva, imp_sz = struct.unpack_from('<II', b, dd + 8)  # import table [1]
if imp_rva:
    off = file_off(imp_rva)
    k = 0
    while True:
        ilt, _, _, name_rva, iat_rva = struct.unpack_from('<IIIII', b, off + k * 20)
        if name_rva == 0:
            break
        dll = b[file_off(name_rva):file_off(name_rva)+64].split(b'\x00')[0].decode('latin1')
        thunk = ilt or iat_rva
        to = file_off(thunk); io = file_off(iat_rva)
        j = 0
        while True:
            val = struct.unpack_from('<Q', b, to + j * 8)[0]
            if val == 0:
                break
            if not (val & (1 << 63)):  # by name
                hint_off = file_off(val & 0x7fffffff)
                fn = b[hint_off + 2:hint_off + 2 + 128].split(b'\x00')[0].decode('latin1')
                IMP[IB + iat_rva + j * 8] = '%s' % fn
            j += 1
        k += 1

# funcoes pdata (primarias): va -> size
funcs = []
for r in csv.reader(open('tools/splat/functions_pdata.csv')):
    if r and r[0].startswith('0x'):
        try:
            funcs.append((int(r[0], 16), int(r[2])))
        except (ValueError, IndexError):
            pass
funcs = sorted(set(funcs))

# varredura POR FUNCAO (range pdata): robusto a dado/padding entre funcoes
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
md.detail = True
refs = {}  # owner_va -> {'str':set,'imp':set}
for va, sz in funcs:
    if sz < 1 or sz > 65536:
        continue
    o = file_off(va - IB)
    if o is None:
        continue
    for i in md.disasm(b[o:o + sz], va):
        for op in i.operands:
            if op.type == capstone.x86.X86_OP_MEM and op.mem.base == capstone.x86.X86_REG_RIP:
                tgt = i.address + i.size + op.mem.disp
                if tgt in STR:
                    refs.setdefault(va, {'str': set(), 'imp': set()})['str'].add(STR[tgt])
                elif tgt in IMP:
                    refs.setdefault(va, {'str': set(), 'imp': set()})['imp'].add(IMP[tgt])

out = '/tmp/d3/strref.csv'
with open(out, 'w', newline='') as f:
    w = csv.writer(f)
    w.writerow(['va', 'n_str', 'n_imp', 'strings', 'imports'])
    for va in sorted(refs):
        d = refs[va]
        ss = ' | '.join(sorted(d['str'])[:8])
        ii = ' | '.join(sorted(d['imp'])[:8])
        if ss or ii:
            w.writerow(['0x%x' % va, len(d['str']), len(d['imp']), ss[:600], ii[:300]])
print('strings indexadas: %d | imports: %d' % (len(STR), len(IMP)))
print('funcoes com ref: %d -> %s' % (sum(1 for v in refs.values() if v['str'] or v['imp']), out))
