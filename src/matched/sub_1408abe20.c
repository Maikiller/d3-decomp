struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_1408ad840(V *, V *);
extern "C" void sub_1408abe20(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_1408ad840(p, q);
    }
}
