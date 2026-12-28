struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_140931150(V *, V *);
extern "C" void sub_140930f10(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_140931150(p, q);
    }
}
