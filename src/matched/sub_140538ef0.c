struct O { virtual void a(); virtual void b(); virtual void c(); virtual int d(); };
struct W { int a; O *p; };
W *sub_140538ef0(W *t, O *p)
{
    t->p = p;
    t->a = p->d();
    return t;
}
