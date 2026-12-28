struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_1407fc140(V *, V *);
extern "C" void sub_1407fac30(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_1407fc140(p, q);
    }
}
