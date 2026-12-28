struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_140847170(V *, V *);
extern "C" void sub_1408451b0(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_140847170(p, q);
    }
}
