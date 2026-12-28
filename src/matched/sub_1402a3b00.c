void sub_140175470(void *, unsigned long long);
void sub_140175470(void *);
extern "C" long sub_140120230(void *);
struct R { void *a; void (*fn)(void *); long rc; char pad[4]; char ctx[8]; };
#pragma code_seg(".x")
struct P { R *p; __forceinline ~P() { if (p) { if (sub_140120230(&p->rc) == 0) { R *r = p; void (*f)(void *) = *(void (*volatile *)(void *))&r->fn; f(r->ctx); sub_140175470(r); } p = 0; } } };
struct Base { char pad[0xa8]; ~Base() throw(); };
struct D : Base { P m; __forceinline ~D() {} };
#pragma code_seg()
void *sub_1402a3b00(D *s, unsigned int f) { s->~D(); if (f & 1) sub_140175470(s, 0xb8); return s; }
