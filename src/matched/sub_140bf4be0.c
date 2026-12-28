typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
typedef struct { u64 a; char* p; u32 n; } S; char* sub_140bf4be0(S* s){ return s->p + (u64)s->n*0x104; }
