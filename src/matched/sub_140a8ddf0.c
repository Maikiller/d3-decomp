typedef unsigned long long u64; typedef long long s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { double m; u64 n; } S;
void sub_140a8ddf0(S *s, s64 *x){ s->n++; s->m += ((double)*x - s->m) / (double)s->n; }
