typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
typedef struct { char a[0x130]; u32 n; } S; u32 sub_140c13150(S* s){ return s->n>>1; }
