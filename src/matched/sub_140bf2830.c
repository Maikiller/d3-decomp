typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
typedef struct { char a[0x58]; u8 f; char b[0x27]; int v; } S; u8 sub_140bf2830(S* s){ if(s->f) return 0; return s->v!=-1; }
