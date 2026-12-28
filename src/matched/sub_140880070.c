struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_140880380(V *, V *);
extern "C" void sub_140880070(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_140880380(p, q);
    }
}
