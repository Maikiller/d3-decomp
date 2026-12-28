struct A { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(void *); };
void sub_1401756f0(void *, void *);
void sub_1401b3330(A *a, void **b, void *p)
{
    if (!p) { a->v4(b); return; }
    sub_1401756f0(*b, p);
    *b = 0;
}
