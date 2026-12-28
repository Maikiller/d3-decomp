struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_140883e60(V *, V *);
extern "C" void sub_140883a20(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_140883e60(p, q);
    }
}
