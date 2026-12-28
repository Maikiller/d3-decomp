typedef unsigned long long u64; typedef long long s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { char p[8]; u32 n; char q[0xbc]; u8 f; char r[3]; u32 cc; } I; typedef struct { char p[0x18]; I *i; } S;
u64 sub_140a65660(S *s, u32 x){ I *i = s->i; if (i->f) { u64 c = i->cc; if (x > (i->n >> 1) + 1) return c + c; return c; } return 1; }
