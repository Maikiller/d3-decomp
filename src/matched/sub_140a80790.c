typedef unsigned long long u64; typedef long long s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct S { void **vt; char p[0x38]; u8 f; } S; typedef struct { u64 a,b; } P;
u8 sub_140a80790(S *s, P *p){ if (!s->f) return 0; return ((u8(*)(S*,u64,u64))s->vt[1])(s, p->a, p->b); }
