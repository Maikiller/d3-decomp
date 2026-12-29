void sub_1407219f0(void *p, void *q)
{
    typedef void (*Fn)(void *,void *);
    if (q == p) return;
    (*(void (***)(void *))p)[3](p);
    (*(Fn **)p)[13](p,q);
}
