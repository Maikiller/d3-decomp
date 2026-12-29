#pragma optimize("", off)
typedef void *(*Query)(unsigned);
typedef int (*Fn)(void *, void *, int, void *, void *);
extern "C" Query g_14185e458;
extern "C" int (*g_14185e460)(unsigned, unsigned __int64 *);
extern "C" int (*g_14185e468)(unsigned, unsigned __int64, int);
extern "C" Fn g_141423608;
extern "C" unsigned char g_141423610;
extern "C" int sub_140019450(void *a, void *b, int c, void *d, void *e)
{
    if (g_14185e458 && !g_141423608 && !g_141423610) {
        g_141423608 = (Fn)g_14185e458(0x6317345c);
        g_141423610 = 1;
    }
    if (!g_141423608)
        return 0xfffffffd;
    struct { Fn f; unsigned __int64 cookie; int r; } s;
    s.f = g_141423608;
    s.cookie = 0;
    g_14185e460 && g_14185e460(0x6317345c, &s.cookie);
    s.r = s.f(a, b, c, d, e);
    g_14185e468 && g_14185e468(0x6317345c, s.cookie, s.r);
    return s.r;
}
