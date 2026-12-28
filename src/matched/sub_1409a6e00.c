struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_1409a6fa0(V *, V *);
extern "C" void sub_1409a6e00(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_1409a6fa0(p, q);
    }
}
