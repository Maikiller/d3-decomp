typedef unsigned __int64 u64;
extern "C" void *sub_140175460(u64);
struct Str {
    char *p;
    u64 size;
    u64 cap : 63;
    u64 local : 1;
    char buf[0x10];
    Str() {
        size = 0;
        p = buf;
        cap = 15;
        local = 1;
        buf[0] = 0;
    }
    void *operator new(u64 n) throw() { return sub_140175460(n); }
    void operator delete(void *, u64);
};
extern "C" Str *g_14180aec8;
extern "C" Str *sub_140607670(char *self)
{
    *(unsigned *)(self + 0x10) |= 0x1;
    if (*(Str **)(self + 0x18) == g_14180aec8)
        *(Str **)(self + 0x18) = new Str;
    return *(Str **)(self + 0x18);
}
