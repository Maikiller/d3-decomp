struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_14089c640(V *, V *);
extern "C" void sub_14089c460(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_14089c640(p, q);
    }
}
