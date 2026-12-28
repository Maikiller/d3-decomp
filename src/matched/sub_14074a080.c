struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_14074c320(V *, V *);
extern "C" void sub_14074a080(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_14074c320(p, q);
    }
}
