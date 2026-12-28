struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_14081b8a0(V *, V *);
extern "C" void sub_140813fc0(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_14081b8a0(p, q);
    }
}
