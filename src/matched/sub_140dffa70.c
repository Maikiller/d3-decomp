struct M {
    char d[0x58];
    M(void *p, void *q) { sub_140dfe350(p, q); }
    void sub_140dfe350(void *, void *);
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
Out sub_140dffa70(__int64 *pa, __int64 *py, void *p, void *q)
{
    return Out(pa, p, q, py);
}
