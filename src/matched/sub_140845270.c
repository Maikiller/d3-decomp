struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_140848a10(V *, V *);
extern "C" void sub_140845270(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_140848a10(p, q);
    }
}
