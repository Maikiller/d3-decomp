struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_140848770(V *, V *);
extern "C" void sub_140845230(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_140848770(p, q);
    }
}
