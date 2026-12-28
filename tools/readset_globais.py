import subprocess, re, struct

EXE = "D3_280_x64.exe"
IMG = 0x140000000
f = open(EXE, 'rb').read()
e = struct.unpack_from('<I', f, 0x3c)[0]; coff = e + 4
nsec = struct.unpack_from('<H', f, coff + 2)[0]; optsz = struct.unpack_from('<H', f, coff + 16)[0]
opt = coff + 20
# sections
sects = opt + optsz
SECS = []
for i in range(nsec):
    s = sects + i*40
    nm = f[s:s+8].rstrip(b'\x00').decode('latin1')
    vs = struct.unpack_from('<I', f, s+8)[0]; vo = struct.unpack_from('<I', f, s+12)[0]
    ro = struct.unpack_from('<I', f, s+20)[0]; ch = struct.unpack_from('<I', f, s+36)[0]
    SECS.append((nm, IMG+vo, IMG+vo+vs, ro, vo, vs, bool(ch&0x80000000), bool(ch&0x20000000)))
def sec_of(va):
    for (nm,a,b,ro,vo,vs,w,x) in SECS:
        if a<=va<b: return (nm,w,x)
    return ("?",False,False)
def va2off(va):
    for (nm,a,b,ro,vo,vs,w,x) in SECS:
        if a<=va<b: return ro+(va-a)
# .pdata (data dir 3) -> function bounds
dd3 = opt + 112 + 3*8
pd_rva = struct.unpack_from('<I', f, dd3)[0]; pd_sz = struct.unpack_from('<I', f, dd3+4)[0]
pd_off = va2off(IMG+pd_rva)
FUNCS = []
for i in range(pd_sz//12):
    b,e2,u = struct.unpack_from('<III', f, pd_off+i*12)
    FUNCS.append((IMG+b, IMG+e2))
FUNCS.sort()
import bisect
STARTS = [x[0] for x in FUNCS]
STARTS_SET = set(STARTS)
def func_bounds(va):
    i = bisect.bisect_right(STARTS, va) - 1
    if i >= 0 and FUNCS[i][0] <= va < FUNCS[i][1]: return FUNCS[i]
    # leaf/no unwind: limit at the next known function start (avoids leaking)
    j = bisect.bisect_right(STARTS, va)
    return (va, STARTS[j] if j < len(STARTS) else va+0x200)

LINE = re.compile(r'^\s+([0-9a-f]+):\s+(?:[0-9a-f]{2} )+\s*([a-z][a-z0-9]*)\s+(.*)$')
RIP = re.compile(r'#\s*0x([0-9a-f]+)')
CALL = re.compile(r'^(call|jmp)\s+0x([0-9a-f]+)')

def disasm(va, is_case=False):
    if is_case:
        end = va + 0x200
    else:
        b,end = func_bounds(va)
    out = subprocess.run(["objdump","-d","-M","intel",f"--start-address={hex(va)}",
                          f"--stop-address={hex(end)}", EXE], capture_output=True, text=True).stdout
    insns = []
    for ln in out.splitlines():
        m = LINE.match(ln)
        if not m: continue
        mn = m.group(2); ops = m.group(3)
        if mn=='int3': break   # padding between functions (bounds are already tight)
        insns.append((int(m.group(1),16), mn, ops))
        if is_case and (mn=='ret' or (mn=='jmp' and '0x1405ba655' in ops)): break
        if not is_case and mn=='ret': break
    return insns

def extract(entry, is_case, maxdepth=2, budget=40):
    reads = {}  # va -> (depth, mn, ops, sec)
    seen = set()
    bud = [budget]
    def walk(va, depth, case):
        if depth>maxdepth or va in seen or bud[0]<=0: return
        seen.add(va); bud[0]-=1
        for (addr,mn,ops) in disasm(va, case):
            mr = RIP.search(ops)
            if mr and 'PTR [rip' in ops:
                # store = mov* with memory in the 1st operand; test/cmp/and/or = read (or rmw)
                store = mn.startswith('mov') and ('PTR [rip' in ops.split(',')[0])
                if not store:
                    tgt = int(mr.group(1),16); nm,w,x = sec_of(tgt)
                    if not x and (tgt not in reads or depth<reads[tgt][0]):
                        reads[tgt] = (depth,mn,ops.strip(),(nm,w))
            elif mr and mn=='lea':
                tgt = int(mr.group(1),16); nm,w,x = sec_of(tgt)
                if not x and (tgt not in reads or depth<reads[tgt][0]):
                    reads[tgt] = (depth,'lea',ops.strip(),(nm,w))
            if mn in ('call','jmp'):
                m2 = re.match(r'0x([0-9a-f]+)', ops)
                if m2:
                    t = int(m2.group(1),16); nm,w,x = sec_of(t)
                    # call: always follows. jmp: only if the target is the START of a function (tailcall), not a loop.
                    if x and (mn=='call' or t in STARTS_SET):
                        walk(t, depth+1, False)
    walk(entry, 0, is_case)
    return reads

HANDLERS = [
    (50,  0x1404c0050, False, "trampolim->0x1403aee80(lookup)->0x1403b1fd0(float)"),
    (159, 0x1401ca030, False, "setter flat"),
    (210, 0x1405bbe90, False, "setter 3xu32"),
    (211, 0x140261860, False, "setter flat"),
    (151, 0x1405b61f1, True,  "case inline"),
    (55,  0x1405b3766, True,  "case inline"),
]
print("opcode,global_va,tipo,secao,profundidade,instr,obs")
for (op,va,isc,obs) in HANDLERS:
    r = extract(va, isc)
    for tgt,(depth,mn,ops,(nm,w)) in sorted(r.items(), key=lambda kv:(kv[1][0],kv[0])):
        if w: tipo = 'flag' if mn in ('test','and','or','cmp') else ('ptr' if 'QWORD' in ops else 'dado')
        else: tipo = 'const'
        print(f"{op},0x{tgt:x},{tipo},{nm},{depth},{mn},{obs}")
