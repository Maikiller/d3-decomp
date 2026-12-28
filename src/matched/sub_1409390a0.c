struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_14093ae30(V *, V *);
extern "C" void sub_1409390a0(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_14093ae30(p, q);
    }
}
