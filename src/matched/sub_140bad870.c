typedef unsigned __int64 u64;
extern "C" void *sub_140baaf90(void *, void *, int);
extern "C" void sub_140baaee0(void *, int);
struct E { char d[0xc0]; };
struct Alloc; struct Vt { void *s0,*s1,*s2; void *(*alloc)(Alloc *, u64 *, u64, int); void *s4,*s5,*s6; void (*dealloc)(Alloc *, void *); }; struct Alloc { Vt *vt; };
struct H { Alloc *al; }; struct V { H a; E *data; int count; int cap; }; extern "C" void sub_140bad870(V *v, unsigned n) { u64 got; Alloc *al = v->a.al; void *(*f)(Alloc *, u64 *, u64, int) = al->vt->alloc; void *mem = f(al, &got, (u64)n * sizeof(E), 8); E *nd = (E *)sub_140baaf90(mem, v->data, v->count); sub_140baaee0(v->data, v->count); v->a.al->vt->dealloc(v->a.al, v->data); v->data = nd; v->cap = (int)(got / sizeof(E)); }
