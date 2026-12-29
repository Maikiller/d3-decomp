extern "C" void g_140fce128(void *, void *, int);
typedef void (*Mgr)(void *, void *, int);
struct Fn {
    void *inv;
    Mgr *mgr;
    char st[0x10];
    Fn(Fn &&o)
    {
        Mgr fn = o.mgr[0];
        fn(st, o.st, 0x2);
        inv = o.inv;
        mgr = o.mgr;
        o.inv = 0;
        o.mgr = (Mgr *)g_140fce128;
    }
    ~Fn();
};
struct M {
    char d[0xe0 - 0x20];
    M(void *s) { sub_140e01860(s); }
    void sub_140e01860(void *);
    ~M();
};
struct Bound {
    Fn f;
    M m;
    __int64 y;
    Bound(Fn &&f_, void *s, __int64 *py) : f((Fn &&)f_), m(s), y(*py) {}
};
struct Out {
    __int64 a;
    Bound b;
    Out(__int64 *pa, Fn &f_, void *s, __int64 *py) : a(*pa), b((Fn &&)f_, s, py) {}
};
Out sub_140dff470(__int64 *pa, __int64 *py, void *s, Fn &f)
{
    return Out(pa, f, s, py);
}
