import sys, re, struct, bisect
from collections import defaultdict, Counter

EXE='D3_280_x64.exe'; IMG=0x140000000
f=open(EXE,'rb').read()
e=struct.unpack_from('<I',f,0x3c)[0]; coff=e+4
nsec=struct.unpack_from('<H',f,coff+2)[0]; optsz=struct.unpack_from('<H',f,coff+16)[0]
opt=coff+20; sects=opt+optsz
SECS=[]
for i in range(nsec):
    s=sects+i*40; nm=f[s:s+8].rstrip(b'\x00').decode('latin1')
    vs=struct.unpack_from('<I',f,s+8)[0]; vo=struct.unpack_from('<I',f,s+12)[0]; ro=struct.unpack_from('<I',f,s+20)[0]
    ch=struct.unpack_from('<I',f,s+36)[0]
    SECS.append((nm,IMG+vo,IMG+vo+vs,ro,bool(ch&0x80000000),bool(ch&0x20000000)))
def sec(va):
    for (nm,a,b,ro,w,x) in SECS:
        if a<=va<b: return (nm,w,x)
    return ('?',False,False)
def va2off(va):
    for (nm,a,b,ro,w,x) in SECS:
        if a<=va<b: return ro+(va-a)
    return None
dd3=opt+112+3*8; pr,ps=struct.unpack_from('<II',f,dd3); pdo=va2off(IMG+pr)

# --- .pdata with chunk STITCHING (CHAININFO -> parent) ---
entries=[]           # (begin, end, is_chain, parent_begin|None)
for i in range(ps//12):
    b,e2,u=struct.unpack_from('<III',f,pdo+i*12)
    uo=va2off(IMG+u); is_chain=False; parent=None
    if uo is not None and uo+4<=len(f):
        if (f[uo]>>3)&0x4:               # UNW_FLAG_CHAININFO
            is_chain=True
            cnt=f[uo+2]                   # CountOfCodes
            coff=uo+4+((cnt+1)&~1)*2      # paired slots -> RUNTIME_FUNCTION of the parent
            if coff+4<=len(f):
                parent=IMG+struct.unpack_from('<I',f,coff)[0]
    entries.append((IMG+b,IMG+e2,is_chain,parent))

by_begin={b:(b,e2,ic,pa) for (b,e2,ic,pa) in entries}
def root_of(b):
    cur=b; seen=set()
    while True:
        ent=by_begin.get(cur)
        if ent is None: return cur
        b2,e2,ic,pa=ent
        if not ic or pa is None or pa in seen: return b2
        seen.add(pa); cur=pa

chunks=defaultdict(list)                  # root -> [(begin,end)]
for (b,e2,ic,pa) in entries:
    chunks[root_of(b)].append((b,e2))
intervals=[]                              # (begin,end,root) to locate an instruction
for r,cl in chunks.items():
    for (b,e2) in cl: intervals.append((b,e2,r))
intervals.sort(); IB=[x[0] for x in intervals]
def belong(addr):
    i=bisect.bisect_right(IB,addr)-1
    if i>=0 and intervals[i][0]<=addr<intervals[i][1]: return intervals[i][2]
    return None
def internal(root,t):
    for (b,e2) in chunks[root]:
        if b<=t<e2: return True
    return False

ARGBASE=re.compile(r'PTR \[(rcx|rdx|r8|r9)\b')
MEMBASE=re.compile(r'PTR \[([a-z][a-z0-9]*)')
# "flat" bases: args (rcx/rdx/r8/r9), stack (rsp/rbp), const (rip). Any
# other base (rax/rbx/rsi/rdi/r10-r15) = computed/loaded pointer -> ENCADEADO (chained).
OKBASE={'rcx','rdx','r8','r9','rsp','rbp','rip'}
LINE=re.compile(r'^\s+([0-9a-f]+):\t[0-9a-f ]+\t([a-z][a-z0-9]*)\s*(.*)$')
RIP=re.compile(r'#\s*0x([0-9a-f]+)')
TGT=re.compile(r'^0x([0-9a-f]+)')
HW=('cpuid','rdtsc','rdtscp','syscall','sysenter','hlt','in','out','ud2','int3','int','lgdt','lidt','wrmsr','rdmsr')
XMM_SET=set(('movss','movsd','movups','movaps','mulss','mulsd','addss','addsd','subss','subsd',
     'divss','divsd','comiss','comisd','ucomiss','cvtsi2ss','cvtsi2sd','cvttss2si','cvttsd2si',
     'sqrtss','sqrtsd','movd','movq','pxor','andps','orps','xorps','mulps','addps','subps',
     'unpcklps','shufps','minss','maxss','cvtss2sd','cvtsd2ss','rsqrtss','movhps','movlps'))

F=defaultdict(lambda:{'n':0,'calltx':0,'callind':0,'wdata':0,'rdata_w':0,'rconst':0,'xmm':0,
                      'argptr':0,'ret':0,'hw':0,'bytes':0,'derefo':0})

for ln in sys.stdin:
    m=LINE.match(ln)
    if not m: continue
    addr=int(m.group(1),16); mn=m.group(2); ops=m.group(3)
    r=belong(addr)
    if r is None: continue
    d=F[r]; d['n']+=1
    if mn=='ret': d['ret']+=1
    if mn in HW or 'gs:' in ops or 'fs:' in ops: d['hw']+=1
    if mn in XMM_SET or mn.endswith('ps') or mn.endswith('pd') or mn[:3]=='cvt': d['xmm']+=1
    if mn in ('call','jmp'):
        mt=TGT.match(ops)
        if mt:
            t=int(mt.group(1),16)
            if not internal(r,t):
                nm,w,x=sec(t)
                d['calltx' if x else 'callind']+=1
        elif 'PTR' in ops or any(rg in ops for rg in ('rax','rbx','rcx','rdx','rsi','rdi','r8','r9','r1')):
            d['callind']+=1
    mr=RIP.search(ops)
    if mr and 'PTR [rip' in ops:
        t=int(mr.group(1),16); nm,w,x=sec(t)
        store = mn.startswith('mov') and ('PTR [rip' in ops.split(',')[0])
        if w and not x: d['rdata_w' if not store else 'wdata']+=1
        elif not x: d['rconst']+=1
    if ARGBASE.search(ops): d['argptr']+=1
    for bm in MEMBASE.finditer(ops):
        if bm.group(1) not in OKBASE: d['derefo']+=1

# size (sum of the chunks) and span per root
def tam_de(r):
    return sum(e2-b for (b,e2) in chunks[r])
def nchunks(r):
    return len(chunks[r])

def bucket(n): return 'stub' if n<=3 else 'pequena' if n<=9 else 'media' if n<=29 else 'grande' if n<=99 else 'complexa'

cats=defaultdict(int); rows=[]
for r,d in F.items():
    if d['n']==0: continue
    tam=tam_de(r); nc=nchunks(r)
    leaf = d['calltx']==0 and d['callind']==0
    isf = d['xmm']>0
    base_sig='float' if isf else 'int'
    if d['hw']>0: cat='excl_hw'
    elif d['callind']>0: cat='excl_indireto'
    elif d['ret']==0: cat='excl_noret'                 # never returns (thrower/noreturn)
    elif d['wdata']>0: cat='excl_escreve_global'
    elif tam>2000 or d['n']>600: cat='excl_grande'
    elif leaf and d['rdata_w']>0: cat='leaf_le_global'
    elif leaf and d['argptr']>0:
        if d['derefo']>0: cat=('tierBc_float' if isf else 'tierBc_int')   # ENCADEADO (chained, defer)
        else: cat=('tierBf_float' if isf else 'tierBf_int')               # FLAT (direct arena)
    elif leaf: cat=('tierA_float' if isf else 'tierA_int')
    elif d['calltx']>0: cat='chama_text'
    else: cat='outro'
    cats[cat]+=1
    rows.append((r,cat,tam,nc,base_sig,d))

import csv
out=open('docs/data/f4-offline-candidatos.csv','w',newline='')
w=csv.writer(out); w.writerow(['va','categoria','tier','tam','assinatura_provavel','bucket','n_insn','n_chunks','argptr','derefo','rglobal','xmm','motivo'])
EMIT=('tierA_float','tierA_int','tierBf_float','tierBf_int','tierBc_float','tierBc_int','leaf_le_global')
TIER={'tierA_float':'A','tierA_int':'A','tierBf_float':'Bflat','tierBf_int':'Bflat',
      'tierBc_float':'Bchain','tierBc_int':'Bchain','leaf_le_global':'global'}
ncand=0
for (r,cat,tam,nc,sig,d) in sorted(rows,key=lambda x:x[0]):
    if cat not in EMIT or d['n']<4: continue
    mot=f"calls_tx={d['calltx']} argptr={d['argptr']} derefo={d['derefo']} le_global={d['rdata_w']} chunks={nc}"
    w.writerow([f"0x{r:x}",cat,TIER[cat],tam,sig,bucket(d['n']),d['n'],nc,d['argptr'],d['derefo'],d['rdata_w'],d['xmm'],mot])
    ncand+=1
out.close()

print("=== CONTAGEM POR CATEGORIA (COSTURADO; %d funcoes) ===" % sum(cats.values()))
for k in sorted(cats,key=lambda k:-cats[k]): print(f"  {k:22} {cats[k]}")
multi=sum(1 for (r,cat,tam,nc,sig,d) in rows if nc>1)
print(f"\nfuncoes multi-chunk (costuradas): {multi}")
ba=Counter()
for (r,cat,tam,nc,sig,d) in rows:
    if cat in ('tierA_float','tierA_int') and d['n']>=4: ba[(('float' if 'float' in cat else 'int'),bucket(d['n']))]+=1
print("\n=== TIER A por tamanho (>=4 insn) ===   int / float")
for k in ['pequena','media','grande','complexa']:
    print(f"  {k:10} {ba.get(('int',k),0):5} / {ba.get(('float',k),0):4}")
def cnt(pred): return sum(1 for x in rows if pred(x[1]) and x[5]['n']>=4)
tia=cnt(lambda c:c in ('tierA_float','tierA_int')); tiaf=cnt(lambda c:c=='tierA_float')
bf=cnt(lambda c:c in ('tierBf_float','tierBf_int')); bff=cnt(lambda c:c=='tierBf_float')
bc=cnt(lambda c:c in ('tierBc_float','tierBc_int')); bcf=cnt(lambda c:c=='tierBc_float')
print(f"\nTIER A >=4: {tia} (float {tiaf}, int {tia-tiaf})")
print(f"TIER B FLAT (arena direta, REPARTIVEL) >=4: {bf} (float {bff}, int {bf-bff})")
print(f"TIER B ENCADEADO (defer) >=4: {bc} (float {bcf}, int {bc-bcf})")
print(f"leaf_le_global >=4: {cnt(lambda c:c=='leaf_le_global')}")
print(f"chama_text (transitivo): {cats.get('chama_text',0)}  | CSV: {ncand} linhas")
print("NOTA: PADDING nao-deterministico e subconjunto do FLAT, detectado no teste (difs em byte de lixo), nao na triagem.")
