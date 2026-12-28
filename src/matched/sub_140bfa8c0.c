typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
typedef struct { char c[16]; } E; typedef struct { u64 a; E* p; u32 n; } S; E* sub_140bfa8c0(S* s){ return s->p + (s->n-1); }
