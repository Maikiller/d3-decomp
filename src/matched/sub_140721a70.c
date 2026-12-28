struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_140722e30(V *, V *);
extern "C" void sub_140721a70(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_140722e30(p, q);
    }
}
