struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_140b0e3f0(V *, V *);
extern "C" void sub_140b0afa0(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_140b0e3f0(p, q);
    }
}
