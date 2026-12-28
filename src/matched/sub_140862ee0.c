struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_140864660(V *, V *);
extern "C" void sub_140862ee0(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_140864660(p, q);
    }
}
