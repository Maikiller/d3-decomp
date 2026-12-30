typedef unsigned __int64 u64;
extern "C" void *sub_140175c00(u64, int, const char *, int);
extern "C" void sub_140175be0(void *);
extern "C" char g_140fea350[];
struct Tag {};
extern "C" void sub_140467150(char *, char *, Tag);
struct sub_1409353b0 { char d[0x20]; sub_1409353b0(const sub_1409353b0 &); ~sub_1409353b0(); };
struct Vec;
extern "C" void sub_1406b9cd0(Vec *, const Vec *);
struct Vec {
    char *p; u64 size; __int64 cap;
    Vec(const Vec &o) { sub_1406b9cd0(this, &o); }
    ~Vec() { Tag t; sub_140467150(p, p + size * 48, t); if (cap >= 0) { sub_140175be0(p); p = 0; } }
};
struct F { sub_1409353b0 m; Vec v; void *x; };
inline void *operator new(u64 n, int align, const char *file, int line) noexcept(false) { return sub_140175c00(n, align, file, line); }
inline void operator delete(void *, int, const char *, int) {}
static __forceinline void construct(F *const &p, const F &s) { p->F::F(s); }
extern "C" void sub_1406bfb20(F **a, F **b, int op) {
    switch (op) {
    case 0: {
        F *p = *a;
        p->~F();
        sub_140175be0(p);
        break;
    }
    case 1:
    {
        F *n = (F *)sub_140175c00(0x40, 8, g_140fea350, 0xc4);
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
