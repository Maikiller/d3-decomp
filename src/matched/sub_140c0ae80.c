typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
typedef struct { char c[80]; } E; typedef struct { u64 a; E* p; u32 n; } S; E* sub_140c0ae80(S* s){ return s->p + (s->n-1); }
