struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_1409315c0(V *, V *);
extern "C" void sub_140930f50(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_1409315c0(p, q);
    }
}
