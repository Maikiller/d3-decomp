struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_140817c90(V *, V *);
extern "C" void sub_140813f40(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_140817c90(p, q);
    }
}
