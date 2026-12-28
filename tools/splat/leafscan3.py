import csv,struct,re,capstone,os,bisect
b=open('D3_280_x64.exe','rb').read(); IB=0x140000000
e=struct.unpack_from('<I',b,0x3c)[0]; ns=struct.unpack_from('<H',b,e+6)[0]
sb=e+24+struct.unpack_from('<H',b,e+20)[0]
secs=[struct.unpack_from('<IIII',b,sb+i*40+8) for i in range(ns)]
def off(rva):
    for vs,va,vr,rp in secs:
        if va<=rva<va+max(vs,vr): return rp+(rva-va)
# pdata: va -> size, flag chained
pd={}; chained=set(); starts=set()
for r in csv.reader(open('tools/splat/functions_pdata.csv')):
    if r and r[0].startswith('0x'):
        va=int(r[0],16); sz=int(r[2]); starts.add(va)
        urva=int(r[3],16); o=off((urva-IB) if urva>=IB else urva)
        if o is not None and (b[o]>>3)&0x4: chained.add(va)
        else: pd[va]=sz
for r in csv.reader(open('tools/splat/slots_text.csv')):
    if r and r[0].startswith('0x'): starts.add(int(r[0],16))
starts=sorted(starts)
matched=set(int(x[0],16) for x in csv.reader(open('docs/data/matched.csv')) if x and x[0].startswith('0x'))
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64)
BR={'call','jmp','je','jne','jg','jge','jl','jle','ja','jae','jb','jbe','js','jns','jo','jno','jp','jnp','loop','loope','loopne','jcxz','jecxz','jrcxz'}
TERM={'ret','retf','iret','iretd','iretq'}
def is_leaf(va,sz):
    o=off(va-IB)
    if o is None or sz<2 or sz>4096: return False
    code=b[o:o+sz]; seen=0; insns=[]
    for ins in md.disasm(code,va):
        seen+=ins.size; insns.append(ins)
        if '[rip' in ins.op_str: return False
        if ins.mnemonic=='call': return False
        if ins.mnemonic in BR:
            mm=re.search(r'0x([0-9a-f]+)',ins.op_str)
            if mm and not (va<=int(mm.group(1),16)<va+sz): return False
    if seen<sz-16 or not insns: return False   # disassembled ~everything
    # TERMINATION: the last real instruction (outside int3/nop padding) has to be ret
    last=insns[-1]
    while last.mnemonic in ('int3','nop') and len(insns)>1:
        insns.pop(); last=insns[-1]
    return last.mnemonic in TERM
leaf=[]
# 1) non-matched pdata primaries, size AUTHORITATIVE from pdata
for va,sz in pd.items():
    if va in matched or va in chained: continue
    if is_leaf(va,sz): leaf.append((va,sz))
# 2) non-matched non-pdata (slots): size = up to the next start
for va in starts:
    if va in pd or va in chained or va in matched: continue
    i=bisect.bisect_right(starts,va); nxt=starts[i] if i<len(starts) else va+256
    sz=min(nxt-va,2048)
    # trim final cc/90 padding
    o=off(va-IB)
    if o:
        while sz>2 and b[o+sz-1] in (0xcc,0x90): sz-=1
    if is_leaf(va,sz): leaf.append((va,sz))
leaf=sorted(set(leaf))
open('/tmp/d3/pureleaf3.csv','w').write('\n'.join('0x%x,%d'%(v,s) for v,s in leaf))
print("FOLHAS v3 (tamanho pdata autoritativo, nao-matched):",len(leaf))
