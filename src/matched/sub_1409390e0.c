struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_14093d510(V *, V *);
extern "C" void sub_1409390e0(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_14093d510(p, q);
    }
}
