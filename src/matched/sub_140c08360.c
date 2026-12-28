typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
typedef struct { char c[128]; } E; typedef struct { u64 a; E* p; } S; int sub_140c08360(S* s, E* e){ return (int)(e - s->p); }
