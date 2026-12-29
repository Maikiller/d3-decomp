extern "C" void sub_140175be0(void *);
extern "C" void sub_140175470(void *, unsigned __int64);
struct Str {
    char *data; __int64 size; __int64 cap; char rest[0x10];
    ~Str() { if (cap >= 0) sub_140175be0(data); }
    static void operator delete(void *p, unsigned __int64 n) { sub_140175470(p, n); }
};
extern "C" Str *g_14180aec8;
__forceinline void destroy(Str *s) { if (s != g_14180aec8) delete s; }
extern "C" void sub_1409b24c0(char *p)
{
    destroy(*(Str **)(p + 0x70));
    destroy(*(Str **)(p + 0xb0));
    destroy(*(Str **)(p + 0xb8));
    destroy(*(Str **)(p + 0xc0));
}
