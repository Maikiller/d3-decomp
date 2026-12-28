extern "C" long f_120230(void *p);
extern "C" void f_175470(void *p);
struct Ctl { void *vt; void (*del)(void *); char rc[8]; char obj[8]; };
struct A { char b[0x1d0]; A(void *s); ~A(); };
struct B {
    Ctl *p;
    void *q;
    B(A &a);
    ~B();
};
#pragma code_seg(".text$zz")
__forceinline B::~B() {
        if (p) {
            if (!f_120230(p->rc)) {
                Ctl *c = p;
                void (*d)(void *) = c->del;
                d(c->obj);
                f_175470(c);
            }
            p = 0;
        }
    }
#pragma code_seg()
struct X { void **vt; };
extern "C" X *f_5db520(void);
extern int g_11f678;
struct O { char p[0x18]; char done; };
void f(O *o, void *arg)
{
    if (!o->done) {
        o->done = 1;
        X *x = f_5db520();
        void (*fn)(X *, int, B *) = (void (*)(X *, int, B *))x->vt[0xf8 / 8];
        A a(arg);
        B b(a);
        fn(x, g_11f678, &b);
    }
}
