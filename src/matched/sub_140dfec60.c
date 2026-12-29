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
struct T { char d[0x28]; T(const T &) ; ~T(); };
struct Obj { void *vt; int refs; };
struct Ref { Obj *p; Ref(const Ref &o) : p(o.p) { if (p) ++p->refs; } ~Ref(); };
struct Inner {
    Func func; T t; Ref r; char pad[0x10]; void *p;
    Inner(Func &f, const T &a, const Ref &b, void *const &c) : func(f), t(a), r(b), p(c) {}
};
struct Ret {
    void *key; Inner inner;
    Ret(void *const &k, Func &f, const T &a, const Ref &b, void *const &c) : key(k), inner(f, a, b, c) {}
    ~Ret();
};
Ret sub_140dfec60(void *const &k, void *const &c, int u1, int u2, const Ref &b, const T &a, Func &f)
{
    return Ret(k, f, a, b, c);
}
