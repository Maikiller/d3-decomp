struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_140a53ad0(V *, V *);
extern "C" void sub_140a53260(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_140a53ad0(p, q);
    }
}
