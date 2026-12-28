struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_1408640d0(V *, V *);
extern "C" void sub_140862ea0(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_1408640d0(p, q);
    }
}
