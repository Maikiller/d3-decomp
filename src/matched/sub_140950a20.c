struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_1409510e0(V *, V *);
extern "C" void sub_140950a20(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_1409510e0(p, q);
    }
}
