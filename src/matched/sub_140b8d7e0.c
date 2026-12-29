struct A;
struct VT { void *f0, *f1, *f2; void *(*alloc)(A *, unsigned __int64 *, unsigned __int64, int); void *f4, *f5, *f6; void (*release)(A *, void *); };
struct A { VT *vt; };
extern "C" void *sub_140b8d0b0(void *, void *, unsigned);
struct V { A *a; void *data; unsigned count; unsigned cap; };
extern "C" void sub_140b8d7e0(V *v, unsigned n)
{
    unsigned __int64 got;
    void *(*fn)(A *, unsigned __int64 *, unsigned __int64, int) = v->a->vt->alloc;
    void *m = fn(v->a, &got, (unsigned __int64)n * 0x50, 8);
    void *r = sub_140b8d0b0(m, v->data, v->count);
    v->a->vt->release(v->a, v->data);
    v->data = r;
    v->cap = (unsigned)(got / 0x50);
}
