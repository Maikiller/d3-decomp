typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
int sub_140c7b000(u8*o,int i,void**out){ if(out && (u32)i<=7){ void*p=((void**)(o+0x10f68))[i]; *out=p; return !p?9:0; } return 0x1f; }
