extern "C" int sub_140c81340(void *, void **, void **);
extern "C" int sub_140c80d90(void *);
extern "C" void sub_140c7c0e0(void *);
extern "C" void sub_140c814b0(int, int, void *, const char *, char *);
extern "C" char *g_1414150b0;
extern "C" const char g_141194098[];
struct Lock {
    void *h;
    Lock() : h(0) {}
    ~Lock() { if (h) sub_140c7c0e0(h); }
};
static __forceinline int acquire(void *s, void **impl, Lock &l) { int r = sub_140c81340(s, impl, &l.h); if (!r) r = sub_140c80d90(*impl); return r; }
extern "C" int sub_140c77030(void *system)
{
    void *impl;
    Lock lock;
    int result = acquire(system, &impl, lock);
    if (result && (*(unsigned *)(g_1414150b0 + 0x10) & 0x80)) {
        char params[0x100];
        params[0] = 0;
        sub_140c814b0(result, 1, system, g_141194098, params);
    }
    return result;
}
