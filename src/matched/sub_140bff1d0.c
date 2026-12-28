typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
u32 sub_140bff1d0(u8* p){ u32 x=0; int i; for(i=0;i<16;i++) x^=p[i]; return ((x>>4)^x)&0xf; }
