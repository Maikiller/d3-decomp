struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_1407a3710(V *, V *);
extern "C" void sub_140791ea0(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_1407a3710(p, q);
    }
}
