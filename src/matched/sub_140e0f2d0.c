typedef unsigned __int64 u64;
extern "C" void sub_140175be0(void *);
extern "C" int sub_140170f40(int, int, int);
extern "C" const char g_1412005b0[];
extern "C" void sub_140170df0(int, int, int, const char *, ...);
struct Buf {
    char *data; u64 size; u64 cap; char sso[0x10];
    ~Buf() { if (!(cap & 0x8000000000000000ULL)) sub_140175be0(data); }
};
struct Src { Buf sub_140ad8e20(); };
struct Callback {
    void (*fn)(int *, void *);
    void *pad;
};
static __forceinline void report(int code, const char *text) { sub_140170df0(2, 3, 0, g_1412005b0, code, text); }
extern "C" void sub_140e0f2d0(void *self, int *status, Src *src, Callback *cb)
{
    if (*status && sub_140170f40(2, 3, 0))
        report(*status, src->sub_140ad8e20().data);
    cb->fn(status, (char *)cb + 0x10);
}
