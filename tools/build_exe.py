#!/usr/bin/env python3
# Phase 1 builder: templates on the original and injects the bytes compiled by US (matched).
# 0 overrides -> reproduces byte-identical. identical matched -> stays byte-identical.
import hashlib,csv,struct,os,sys
ORIG=os.environ.get('D3_ORIG','D3_280_x64.exe')
REPO=os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
base=bytearray(open(ORIG,'rb').read())
orig=bytes(base); orig_sha=hashlib.sha256(orig).hexdigest()
# PE parse for rva->file offset
e=struct.unpack_from('<I',base,0x3c)[0]; nsec=struct.unpack_from('<H',base,e+6)[0]
optsz=struct.unpack_from('<H',base,e+20)[0]; sb=e+24+optsz; IB=0x140000000
secs=[]
for i in range(nsec):
    o=sb+i*40; vs,va,rs,rp=struct.unpack_from('<IIII',base,o+8); secs.append((va,vs,rp,rs))
def rva2off(rva):
    for va,vs,rp,rs in secs:
        if va<=rva<va+max(vs,rs): return rp+(rva-va)
    return None
applied=[]; miss=[]
mcsv=REPO+'/docs/data/matched.csv'
if os.path.exists(mcsv):
    for row in csv.DictReader(open(mcsv)):
        if row.get('status')!='matched': continue
        nome=row['nome']; va=int(row['va'],16); binf=REPO+'/src/matched/%s.bin'%nome
        if not os.path.exists(binf): miss.append(nome); continue
        code=open(binf,'rb').read(); off=rva2off(va-IB)
        if off is None: miss.append(nome); continue
        base[off:off+len(code)]=code; applied.append((nome,va,off,len(code)))
os.makedirs(REPO+'/out',exist_ok=True)
outp=REPO+'/out/D3_280_x64.exe'; open(outp,'wb').write(base)
sha=hashlib.sha256(base).hexdigest()
print("overrides aplicados: %d  (faltando .bin/offset: %d)"%(len(applied),len(miss)))
for nome,va,off,n in applied: print("  %s @0x%x (file 0x%x) %d bytes"%(nome,va,off,n))
print("sha256 nosso    : %s"%sha)
print("sha256 original : %s"%orig_sha)
print("BYTE-IDENTICO   : %s"%(sha==orig_sha))
sys.exit(0 if sha==orig_sha else 2)
