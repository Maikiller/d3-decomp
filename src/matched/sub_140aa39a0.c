struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_140aa3e50(V *, V *);
extern "C" void sub_140aa39a0(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_140aa3e50(p, q);
    }
}
