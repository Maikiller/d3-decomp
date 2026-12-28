struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_1407fd080(V *, V *);
extern "C" void sub_1407facb0(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_1407fd080(p, q);
    }
}
