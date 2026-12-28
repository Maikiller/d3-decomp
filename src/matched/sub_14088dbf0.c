struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_14088fa40(V *, V *);
extern "C" void sub_14088dbf0(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_14088fa40(p, q);
    }
}
