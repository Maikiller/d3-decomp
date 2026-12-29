extern "C" void sub_140175be0(void *);
extern "C" int sub_140170f40(int, int, int);
extern "C" void sub_140170df0(int, int, int, const char *, int, const char *);
extern "C" char g_1411fe648[];
struct Str {
    union { const char *p; char buf[8]; }; unsigned __int64 size, cap; char pad[0x10];
    const char *c_str() const { return p; }
    ~Str() { if (!(cap & 0x8000000000000000ULL)) sub_140175be0((void *)p); }
};
static __forceinline void report(const char *fmt, int code, const char *text) { sub_140170df0(0x2, 0x3, 0, fmt, code, text); }
struct Obj { Str sub_140ad8e20(); };
extern "C" void sub_140de92c0(char *p, int *code) {
    if (*code && sub_140170f40(0x2, 0x3, 0))
        report(g_1411fe648, *code, ((Obj *)(p + 0x20))->sub_140ad8e20().c_str());
    if (*(void **)p)
        (*(void (**)(int, void *))p)(*code, p + 0x10);
}
