typedef unsigned __int64 u64;
extern "C" void *sub_140175c00(u64, int, const char *, int);
extern "C" void sub_140175be0(void *);
extern "C" char g_140fea350[];
struct M;
extern "C" void sub_1409a69b0(M *, const M *);
extern "C" void sub_1409a6ab0(M *);
struct M {
    char d[0x30];
    M(const M &o) { sub_1409a69b0(this, &o); }
    ~M() { sub_1409a6ab0(this); }
};
struct Inner { u64 x; M m; u64 y; };
struct F { u64 a; Inner in; };
static __forceinline void construct(F *const &p, const F &s) { p->F::F(s); }
extern "C" void sub_140df3750(F **a, F **b, int op) {
    switch (op) {
    case 0: {
        F *p = *a;
        p->~F();
        sub_140175be0(p);
        break;
    }
    case 1:
    {
        F *n = (F *)sub_140175c00(0x48, 8, g_140fea350, 0xc4);
        construct(n, **b);
        *a = n;
    }
        break;
    case 2:
        *a = *b;
        break;
    case 3:
        *b = *a;
        break;
    }
}
