typedef unsigned __int64 u64;
struct A { void **vt; };
extern "C" void *sub_140bee9c0(void *, void *, int);
struct V {
    A *p;
    void *data;
    int count;
    int cap;
};
extern "C" void sub_140bf43c0(V *self, unsigned n)
{
    u64 got;
    typedef void *(*Alloc)(void *, u64 *, u64, u64);
    typedef void (*Release)(void *, void *);
    A *a = self->p;
    Alloc f = (Alloc)a->vt[3];
    void *m = sub_140bee9c0(f(a, &got, (u64)n * 0x104, 0x4), self->data, self->count);
    (*(Release *)((char *)self->p->vt + 0x38))(self->p, self->data);
    self->data = m;
    self->cap = (int)(got / 0x104);
}
