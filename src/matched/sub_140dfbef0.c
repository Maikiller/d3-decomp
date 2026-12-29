extern "C" { extern char g_140fce128[]; }
struct Mgr { void (*f)(void *, void *, int); };
struct F {
    void *a; Mgr *m; char buf[0x10];
    F(F &&o) { void (*fn)(void *, void *, int) = o.m->f; fn(buf, o.buf, 2); a = o.a; m = o.m; o.a = 0; o.m = (Mgr *)g_140fce128; }
    ~F();
};
struct sub_140934b00 { char d[0x28]; sub_140934b00(const sub_140934b00 &); ~sub_140934b00(); };
struct In {
    F f; sub_140934b00 x; void *y;
    In(F &&ff, const sub_140934b00 &xx, void **py) : f(static_cast<F &&>(ff)), x(xx), y(*py) {}
};
struct T {
    void *k; In v;
    T(void **pk, void **py, const sub_140934b00 &xx, F &&ff) : k(*pk), v(static_cast<F &&>(ff), xx, py) {}
};
T sub_140dfbef0(void **pk, void **py, const sub_140934b00 &xx, F &&ff)
{
    return T(pk, py, xx, static_cast<F &&>(ff));
}
