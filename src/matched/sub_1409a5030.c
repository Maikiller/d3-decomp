struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_1409a5500(V *, V *);
extern "C" void sub_1409a5030(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_1409a5500(p, q);
    }
}
