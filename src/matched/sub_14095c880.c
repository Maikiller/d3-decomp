struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_14095dbd0(V *, V *);
extern "C" void sub_14095c880(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_14095dbd0(p, q);
    }
}
