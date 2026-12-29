typedef void (*Mgr)(void *, void *, int);
struct Fn {
    void *inv;
    Mgr *mgr;
    char st[0x38 - 0x10];
    Fn(Fn &&o)
    {
        Mgr fn = o.mgr[0];
        fn(st, o.st, 0x1);
        inv = o.inv;
        mgr = o.mgr;
    }
    ~Fn();
};
struct Bound {
    Fn f;
    __int64 y;
    Bound(Fn &&f_, __int64 *py) : f((Fn &&)f_), y(*py) {}
};
struct Out {
    __int64 a;
    Bound b;
    Out(__int64 *pa, Fn &f_, __int64 *py) : a(*pa), b((Fn &&)f_, py) {}
};
Out sub_140ec0c30(__int64 *pa, __int64 *py, void *u, void *v, void *w, Fn &f)
{
    return Out(pa, f, py);
}
