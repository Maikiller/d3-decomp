typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
u32 sub_140590fc0(u8*p){u32 h=0x811c9dc5,i; for(i=0;i<8;i++) h=(h^p[i])*0x1000193; return h;}
