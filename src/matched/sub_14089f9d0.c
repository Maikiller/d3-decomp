void sub_1408a6e00(void*, void**, int*, void**);
extern void *g_5398;
unsigned char sub_140ad2430(void*, void*, int);
struct Obj { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
struct P { char pad[8]; int n; char data[4]; };
int sub_14089f9d0(void *x, struct P *p, Obj *o)
{
    void *r, *t; int s;
    sub_1408a6e00(x, &r, &s, &t);
    if (r != g_5398)
        return 0;
    o->d();
    return sub_140ad2430(o, p->data, p->n);
}
