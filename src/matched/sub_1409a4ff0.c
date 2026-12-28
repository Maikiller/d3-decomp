struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_1409a51a0(V *, V *);
extern "C" void sub_1409a4ff0(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_1409a51a0(p, q);
    }
}
