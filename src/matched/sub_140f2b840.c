struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_140f2c080(V *, V *);
extern "C" void sub_140f2b840(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_140f2c080(p, q);
    }
}
