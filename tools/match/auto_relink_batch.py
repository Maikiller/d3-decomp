#!/usr/bin/env python3
# Roda relink_check --auto em todos os STRUCT, classifica alvos derivados e
# gera lista de promocao (AUTO-RELINK, sem conflito). Auditavel.
import csv, os, re, subprocess, struct, sys
REPO="."
MC=REPO+"/docs/data/matched.csv"
OBJD="/tmp/d3/relink_objs"
EXE="D3_280_x64.exe"
IB=0x140000000

# conjunto de inicios de funcao (pdata)
starts=set()
with open(REPO+"/tools/splat/functions_pdata.csv") as f:
    r=csv.reader(f); next(r)
    for row in r:
        if row: starts.add(int(row[0],16))

# secoes
base=open(EXE,'rb').read(); e=struct.unpack_from('<I',base,0x3c)[0]
nsec=struct.unpack_from('<H',base,e+6)[0]; optsz=struct.unpack_from('<H',base,e+20)[0]
sb=e+24+optsz; SEC=[]
for i in range(nsec):
    o=sb+i*40; name=base[o:o+8].rstrip(b'\0').decode('latin1')
    vs,va,rs,rp=struct.unpack_from('<IIII',base,o+8); ch=struct.unpack_from('<I',base,o+36)[0]
    SEC.append((name,IB+va,IB+va+max(vs,rs),bool(ch&0x20)))
def classify(v):
    for name,lo,hi,code in SEC:
        if lo<=v<hi:
            if name=='.text': return 'text-pdata' if v in starts else 'text-nopdata'
            return name.lstrip('._') or name
    return 'FORA'

rows=list(csv.reader(open(MC)))
struct_vas=[r[0] for r in rows[1:] if len(r)>4 and r[4]=='struct']
print("STRUCT a avaliar:",len(struct_vas))

RE_SYM=re.compile(r'(\S+)=0x([0-9a-fA-F]+)')
promote=[]; audit=[]
for va in struct_vas:
    v=va[2:] if va.startswith('0x') else va
    c=f"{REPO}/src/matched/sub_{v}.c"; b=f"{REPO}/src/matched/sub_{v}.bin"; obj=f"{OBJD}/{v}.obj"
    if not(os.path.exists(c) and os.path.exists(b) and os.path.exists(obj)):
        audit.append((va,'SEM_ARQ','','')); continue
    sz=os.path.getsize(b)
    out=subprocess.run([sys.executable,REPO+"/tools/match/relink_check.py",obj,va,str(sz),"--auto"],
                       capture_output=True,text=True).stdout
    head=out.splitlines()[0] if out else ""
    tag=head.split()[0] if head else "ERRO"
    syms={}
    for ln in out.splitlines():
        if ln.strip().startswith("AUTO-SYMMAP:"):
            for m in RE_SYM.finditer(ln): syms[m.group(1)]=int(m.group(2),16)
    conflict="AUTO-CONFLITO" in out
    cls=sorted({classify(x) for x in syms.values()})
    nbad=sum(1 for x in syms.values() if classify(x) in ('FORA',))
    audit.append((va,tag,'|'.join(cls),'conflito' if conflict else ''))
    if tag in ('AUTO-RELINK','EXACT-RELINK') and not conflict and nbad==0:
        promote.append(va)

with open("/tmp/d3/auto_relink_audit.csv","w",newline="") as f:
    w=csv.writer(f); w.writerow(["va","tag","classes_alvo","obs"])
    for a in audit: w.writerow(a)
from collections import Counter
print("tags:",Counter(a[1] for a in audit))
print("classes de alvo vistas:",Counter(sum((a[2].split('|') for a in audit if a[2]),[])))
print("PROMOVER (AUTO/EXACT-RELINK, sem conflito, sem alvo FORA):",len(promote))
open("/tmp/d3/auto_promote.txt","w").write("\n".join(promote)+"\n")
