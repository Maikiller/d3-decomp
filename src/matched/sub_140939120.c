struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_14093ef40(V *, V *);
extern "C" void sub_140939120(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_14093ef40(p, q);
    }
}
