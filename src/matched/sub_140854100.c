struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_140856460(V *, V *);
extern "C" void sub_140854100(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_140856460(p, q);
    }
}
