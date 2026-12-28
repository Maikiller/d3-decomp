struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_14079acb0(V *, V *);
extern "C" void sub_140791e60(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_14079acb0(p, q);
    }
}
