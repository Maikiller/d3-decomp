struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_14099f490(V *, V *);
extern "C" void sub_14099ed70(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_14099f490(p, q);
    }
}
