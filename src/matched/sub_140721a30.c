struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_1407227e0(V *, V *);
extern "C" void sub_140721a30(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_1407227e0(p, q);
    }
}
