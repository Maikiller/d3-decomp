typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64;
typedef struct { char p[0x50]; u32 n; char q[4]; char *base; char r[0x40]; char *end; } S;
void sub_140d6d600(S *s) { s->end = s->base + (u64)s->n * 32; }
