import os, google.protobuf.descriptor_pb2 as pb2
from google.protobuf import text_format
data=open('D3_280_x64.exe','rb').read()
names=sorted(set(l.strip() for l in open('protonames.txt') if l.strip().endswith('.proto') and not l.strip().startswith('/')))
os.makedirs('pb_full',exist_ok=True)
ok=0;msgs=0;fields=0;svcs=0;enums=0;fails=[];seen=set()
for name in names:
    nb=name.encode(); needle=bytes([0x0A,len(nb)])+nb
    start=0; best=None
    while True:
        off=data.find(needle,start)
        if off<0: break
        start=off+1
        last=0; e=off+len(needle); lim=min(off+200000,len(data))
        while e<lim:
            try:
                fdp=pb2.FileDescriptorProto.FromString(data[off:e])
                if fdp.name.encode()==nb: last=e
            except Exception: pass
            e+=1
            if last and (e-last)>256: break
        if last:
            L=last-off
            if best is None or L>best[1]-best[0]:
                best=(off,last)
    if best:
        off,last=best
        if name in seen: continue
        seen.add(name)
        blob=data[off:last]
        open('pb_full/'+name.replace('/','__')+'.protobin','wb').write(blob)
        fdp=pb2.FileDescriptorProto.FromString(blob)
        ok+=1;msgs+=len(fdp.message_type);svcs+=len(fdp.service);enums+=len(fdp.enum_type)
        fields+=sum(len(m.field) for m in fdp.message_type)
    else: fails.append(name)
print("EXTRAIDOS: %d  | mensagens=%d campos=%d enums=%d services=%d"%(ok,msgs,fields,enums,svcs))
print("Nao-carvados: %s"%(", ".join(fails) if fails else "nenhum"))
print("\n===== AMOSTRA: GameMessage (parcial) =====")
f='pb_full/GameMessage.protobin'
if os.path.exists(f):
    fdp=pb2.FileDescriptorProto.FromString(open(f,'rb').read())
    print("arquivo:",fdp.name,"| deps:",list(fdp.dependency),"| msgs:",len(fdp.message_type))
    for m in fdp.message_type[:4]:
        print(" message %s {"%m.name)
        for fl in m.field[:8]:
            print("   #%d %s (type=%d label=%d)"%(fl.number,fl.name,fl.type,fl.label))
        print(" }")
