struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_140974db0(V *, V *);
extern "C" void sub_1409739d0(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_140974db0(p, q);
    }
}
