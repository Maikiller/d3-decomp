struct A {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void *alloc(unsigned __int64 *, unsigned __int64, int);
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void release(void *);
};
extern "C" char *sub_140bb70b0(void *, void *, unsigned);
extern "C" void sub_140bb7000(void *, unsigned);
struct Vec {
    A *a;
    char *data;
    unsigned n;
    unsigned cap;
};
void sub_140bbb300(Vec *v, unsigned n)
{
    unsigned __int64 got;
    typedef void *(*Alloc)(A *, unsigned __int64 *, unsigned __int64, int);
    Alloc f = (*(Alloc **)v->a)[3];
    void *m = f(v->a, &got, (unsigned __int64)n * 0x28, 0x8);
    char *d = sub_140bb70b0(m, v->data, v->n);
    sub_140bb7000(v->data, v->n);
    v->a->release(v->data);
    v->data = d;
    v->cap = (unsigned)(got / 0x28);
}
