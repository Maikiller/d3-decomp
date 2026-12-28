struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_14095d040(V *, V *);
extern "C" void sub_14095c840(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_14095d040(p, q);
    }
}
