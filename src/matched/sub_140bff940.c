typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
typedef struct { void** c; void** n; } S; S* sub_140bff940(S* s){ s->c=s->n; s->n=(void**)*s->c; return s; }
