struct S;
struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); };
extern "C" void sub_140976930(V *, V *);
extern "C" void sub_140973a10(V *p, V *q)
{
    if (q != p) {
        p->d();
        sub_140976930(p, q);
    }
}
