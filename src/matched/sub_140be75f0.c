typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
typedef struct { void* a; void* b; u32 n; u32 c; char buf[1]; } S;
S* sub_140be75f0(S* s, void* a){ s->a=a; s->b=(char*)s+0x18; s->n=0; s->c=0x80000010; return s; }
