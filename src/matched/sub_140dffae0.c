struct M {
    char d[0x28];
    M(void *p, void *q) { sub_140dfe3d0(p, q); }
    void sub_140dfe3d0(void *, void *);
    ~M();
};
struct Bound {
    M m;
    __int64 y;
    Bound(void *p, void *q, __int64 *py) : m(p, q), y(*py) {}
};
struct Out {
    __int64 a;
    Bound b;
    Out(__int64 *pa, void *p, void *q, __int64 *py) : a(*pa), b(p, q, py) {}
};
Out sub_140dffae0(__int64 *pa, __int64 *py, void *p, void *q)
{
    return Out(pa, p, q, py);
}
