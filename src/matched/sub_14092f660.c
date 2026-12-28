struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_14092f7d0(V *, V *);
extern "C" void sub_14092f660(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_14092f7d0(p, q);
    }
}
