extern "C" { extern void *g_14180aec8; void sub_140175be0(void *); void sub_140175470(void *, unsigned __int64); }
struct Str {
    void *data;
    unsigned __int64 size;
    __int64 capacity;
    char pad[0x10];
    __forceinline ~Str() { if (capacity >= 0) sub_140175be0(data); }
    void operator delete(void *p) { sub_140175470(p, 0x28); }
};
static __forceinline void release(Str *s)
{
    if (s != g_14180aec8 && s)
        delete s;
}
extern "C" void sub_140ac8540(char *p)
{
    release(*(Str **)(p + 0x38));
    release(*(Str **)(p + 0x40));
    release(*(Str **)(p + 0x48));
    release(*(Str **)(p + 0x50));
    release(*(Str **)(p + 0x60));
    release(*(Str **)(p + 0x98));
    release(*(Str **)(p + 0xf0));
    release(*(Str **)(p + 0xf8));
}
