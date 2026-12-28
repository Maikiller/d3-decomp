typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
typedef struct { char c[12]; } E; typedef struct { u64 a; E* p; } S; E* sub_140bfa4c0(S* s, u32 i){ return s->p + i; }
