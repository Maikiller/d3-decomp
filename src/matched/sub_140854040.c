struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_140855690(V *, V *);
extern "C" void sub_140854040(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_140855690(p, q);
    }
}
