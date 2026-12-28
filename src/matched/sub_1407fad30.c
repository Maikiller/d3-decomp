struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_1407fd7b0(V *, V *);
extern "C" void sub_1407fad30(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_1407fd7b0(p, q);
    }
}
