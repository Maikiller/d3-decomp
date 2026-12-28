struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_1407ff1e0(V *, V *);
extern "C" void sub_1407faeb0(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_1407ff1e0(p, q);
    }
}
