struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_14081af20(V *, V *);
extern "C" void sub_140813f80(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_14081af20(p, q);
    }
}
