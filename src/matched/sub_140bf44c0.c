extern "C" char *sub_140baf7e0(void *, void *, unsigned);
struct Al { virtual void v0(); virtual void v1(); virtual void v2(); virtual void *get(unsigned __int64 *actual, unsigned __int64 bytes, int align); virtual void v4(); virtual void v5(); virtual void v6(); virtual void release(void *); };
struct V { Al *a; char *data; unsigned size, cap; };
extern "C" void sub_140bf44c0(V *v, unsigned n)
{
    unsigned __int64 actual;
    char *p = sub_140baf7e0(v->a->get(&actual, (unsigned __int64)n << 5, 8), v->data, v->size);
    v->a->release(v->data);
    v->data = p;
    v->cap = (unsigned)(actual >> 5);
}
