typedef unsigned __int64 u64;
extern "C" char g_140fce128[];
extern "C" void sub_140962c80(void *, void *);
struct Ops { void (*manage)(void *, void *, int); };
struct Fn {
    void *f; Ops *ops; char stor[0x10];
    Fn(Fn &&o) {
        void (*const fn)(void *, void *, int) = o.ops->manage;
        fn(stor, o.stor, 0x2);
        f = o.f; ops = o.ops;
        o.f = 0; o.ops = (Ops *)g_140fce128;
    }
    ~Fn();
};
struct M { char d[0x58 - 0x20]; M(const M &o) { sub_140962c80(this, (void *)&o); } ~M(); };
struct Inner {
    Fn cb; M m; void *x;
    Inner(Fn &&c, const M &mm, void **s) : cb(static_cast<Fn &&>(c)), m(mm), x(*s) {}
};
struct Result {
    void *h; Inner in;
    Result(void **a, Fn &&c, const M &mm, void **s) : h(*a), in(static_cast<Fn &&>(c), mm, s) {}
};
extern "C" Result sub_140dfbdb0(void **a, void **s, void *, void *, const M &mm, Fn &&c) {
    return Result(a, static_cast<Fn &&>(c), mm, s);
}
