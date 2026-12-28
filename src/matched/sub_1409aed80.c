struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_1409afa30(V *, V *);
extern "C" void sub_1409aed80(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_1409afa30(p, q);
    }
}
