#pragma optimize("", off)
typedef void *(*Query)(unsigned);
typedef int (*Fn)(void *, void *, int, void *, void *);
extern "C" Query g_14185e458;
extern "C" int (*g_14185e460)(unsigned, unsigned __int64 *);
extern "C" int (*g_14185e468)(unsigned, unsigned __int64, int);
extern "C" Fn g_141425588;
extern "C" unsigned char g_141425590;
extern "C" int sub_14002aae0(void *a, void *b, int c, void *d, void *e)
{
    if (g_14185e458 && !g_141425588 && !g_141425590) {
        g_141425588 = (Fn)g_14185e458(0x7fa2173a);
        g_141425590 = 1;
    }
    if (!g_141425588)
        return 0xfffffffd;
    struct { Fn f; unsigned __int64 cookie; int r; } s;
    s.f = g_141425588;
    s.cookie = 0;
    g_14185e460 && g_14185e460(0x7fa2173a, &s.cookie);
    s.r = s.f(a, b, c, d, e);
    g_14185e468 && g_14185e468(0x7fa2173a, s.cookie, s.r);
    return s.r;
}
