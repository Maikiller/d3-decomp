struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_1407ffb90(V *, V *);
extern "C" void sub_1407faf70(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_1407ffb90(p, q);
    }
}
