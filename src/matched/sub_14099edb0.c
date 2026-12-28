struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_14099ffe0(V *, V *);
extern "C" void sub_14099edb0(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_14099ffe0(p, q);
    }
}
