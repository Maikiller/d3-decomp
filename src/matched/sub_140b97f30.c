typedef struct A A;
typedef struct { void *a, *b, *c; void *(*alloc)(A *, unsigned __int64 *, unsigned __int64, int); void *d, *e, *f; void (*release)(A *, void *); } VT;
struct A { VT *vt; };
extern void *sub_140b8e220(void *, void *, unsigned);
typedef struct { A *a; void *data; unsigned n; unsigned cap; } V;
void sub_140b97f30(V *v, unsigned count) {
    unsigned __int64 got;
    void *(*f)(A *, unsigned __int64 *, unsigned __int64, int) = v->a->vt->alloc;
    void *p = f(v->a, &got, (unsigned __int64)count * 0x18, 8);
    p = sub_140b8e220(p, v->data, v->n);
    v->a->vt->release(v->a, v->data);
    v->data = p;
    v->cap = (unsigned)(got / 0x18);
}
