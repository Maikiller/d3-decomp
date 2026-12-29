struct Mgr { void (*f)(void *, const void *, int); };
struct F {
    void *a; Mgr *m; char buf[0x20];
    F(const F &o) { void (*fn)(void *, const void *, int) = o.m->f; fn(buf, o.buf, 1); a = o.a; m = o.m; }
    ~F();
};
struct In {
    F f; void *y;
    In(const F &ff, void **py) : f(ff), y(*py) {}
};
struct T {
    void *k; In v;
    T(void **pk, void **py, const F &ff) : k(*pk), v(ff, py) {}
};
T sub_140de3b30(void **pk, void **py, int unused, int unused2, const F &ff)
{
    return T(pk, py, ff);
}
