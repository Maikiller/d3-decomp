struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_1407fed80(V *, V *);
extern "C" void sub_1407fae30(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_1407fed80(p, q);
    }
}
