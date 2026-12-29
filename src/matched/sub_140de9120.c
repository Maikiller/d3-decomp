typedef void (*Op)(void *, void *, int);
struct Mgr { Op fn; };
extern "C" Mgr g_140fce128;
struct Func {
    void *invoker; Mgr *mgr; char storage[0x10];
    Func(Func &o) {
        Op f = o.mgr->fn;
        f(storage, o.storage, 2);
        invoker = o.invoker;
        mgr = o.mgr;
        o.invoker = 0;
        o.mgr = &g_140fce128;
    }
    ~Func();
};
struct T { char d[0x18]; T(const T &) ; ~T(); };
struct U { char d[0x28]; U(const U &); ~U(); };
struct Inner {
    Func func; T t; U u; void *p;
    Inner(Func &f, const T &a, const U &b, void *const &c) : func(f), t(a), u(b), p(c) {}
};
struct Ret {
    void *key; Inner inner;
    Ret(void *const &k, Func &f, const T &a, const U &b, void *const &c) : key(k), inner(f, a, b, c) {}
    ~Ret();
};
Ret sub_140de9120(void *const &k, void *const &c, const U &b, const T &a, Func &f)
{
    return Ret(k, f, a, b, c);
}
