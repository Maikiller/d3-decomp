typedef unsigned long long u64; typedef long long s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { double k; u64 n; } S;
s64 *sub_140a8dda0(S *s, s64 *r){ *r = (s64)((double)s->n * s->k); return r; }
