struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_140847730(V *, V *);
extern "C" void sub_1408451f0(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_140847730(p, q);
    }
}
