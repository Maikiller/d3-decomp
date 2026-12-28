struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_140b0de50(V *, V *);
extern "C" void sub_140b0af60(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_140b0de50(p, q);
    }
}
