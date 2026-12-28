import struct,sys
va=int(sys.argv[1],16); sz=int(sys.argv[2]); IB=0x140000000
b=open('D3_280_x64.exe','rb').read()
e=struct.unpack_from('<I',b,0x3c)[0]; ns=struct.unpack_from('<H',b,e+6)[0]
sb=e+24+struct.unpack_from('<H',b,e+20)[0]; off=None
for i in range(ns):
    o=sb+i*40; vs,sva,rs,rp=struct.unpack_from('<IIII',b,o+8)
    if sva<=va-IB<sva+max(vs,rs): off=rp+(va-IB-sva); break
sys.stdout.write(b[off:off+sz].hex())
