// sub_140c31d60 (27 bytes) EXACT flags: /O2 /GS-
typedef unsigned u32; typedef unsigned long long u64; typedef unsigned char u8; typedef long long i64; typedef unsigned short u16;
struct V { char p[0x50]; void *(*fn)(void*,void*,void*); }; struct S { char p[0x2e8]; struct V *v; };
void *f(void *a, struct S *s, void *c){ if (s && s->v->fn) return s->v->fn(a,s,c); return 0; }
