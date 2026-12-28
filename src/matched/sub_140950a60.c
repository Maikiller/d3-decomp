struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_140951340(V *, V *);
extern "C" void sub_140950a60(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_140951340(p, q);
    }
}
