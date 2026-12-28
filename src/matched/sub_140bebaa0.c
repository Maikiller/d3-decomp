typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
typedef struct { char p[0x30]; void* a; } S; u8 sub_140bebaa0(S* s){ return s->a!=0; }
