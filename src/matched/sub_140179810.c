typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
struct D { ~D(); };
#pragma code_seg(".x")
__forceinline void *operator new(unsigned __int64, void *p) { return p; }
struct N { N *n; N *p; __forceinline ~N() { if (n) { p->n = n; n->p = p; } p = 0; n = 0; } };
struct L { N h; __forceinline ~L() { N *x = h.n; while (x != &h) { N *t = x->n; x->p = 0; x->n = 0; x = t; } h.p = &h; h.n = &h; } };
#pragma code_seg()
void sub_140179810(L *l) { l->~L(); }
