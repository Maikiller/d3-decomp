typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
typedef struct { u64* a; u64 b; } S; S* sub_140bff790(S* s, u64* p){ s->a=p; s->b=*p; return s; }
