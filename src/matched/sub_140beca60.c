typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
typedef struct { u64 a; u64* p; char q[0x14]; u32 n; } S; u64* sub_140beca60(S* s){ return s->p + s->n; }
