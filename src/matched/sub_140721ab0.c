struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_140724fd0(V *, V *);
extern "C" void sub_140721ab0(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_140724fd0(p, q);
    }
}
