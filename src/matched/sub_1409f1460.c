void *sub_140175460(unsigned long long);
void *sub_140299040(void *, void *);
void *sub_1409f44d0(void *, void *, void *);
void sub_140175470(void *) throw();
#pragma code_seg(".x")
__forceinline void *operator new(unsigned long long n) { return sub_140175460(n); }
__forceinline void operator delete(void *p) { sub_140175470(p); }
struct Str { void *p; __forceinline Str() : p(0) {} };
struct Obj { char d[0xb0]; __forceinline void *init(void *a, void *x) { Str s; s.p = sub_140299040(a, &s); return sub_1409f44d0(this, &s, x); } };
struct R { void *p; __forceinline R(void *q) : p(q) {} ~R(); };
__forceinline void *mk(void *a, void **b) {
    void *r = 0;
    Obj *m = (Obj *)operator new(0xb0);
    if (m) r = m->init(a, *b);
    return r;
}
#pragma code_seg()
R sub_1409f1460(void *a, void **b) { return R(mk(a, b)); }
