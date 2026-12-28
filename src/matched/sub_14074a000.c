struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_14074b450(V *, V *);
extern "C" void sub_14074a000(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_14074b450(p, q);
    }
}
