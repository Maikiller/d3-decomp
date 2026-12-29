#pragma optimize("", off)
typedef void *(*Query)(unsigned);
typedef int (*Fn)(void *, int, void *, void *);
extern "C" Query g_14185e458;
extern "C" int (*g_14185e460)(unsigned, unsigned __int64 *);
extern "C" int (*g_14185e468)(unsigned, unsigned __int64, int);
extern "C" Fn g_141423fb0;
extern "C" unsigned char g_141423fb8;
extern "C" int sub_14001eb40(void *a, int b, void *c, void *d)
{
    if (g_14185e458 && !g_141423fb0 && !g_141423fb8) {
        g_141423fb0 = (Fn)g_14185e458(0x6bb1ee5d);
        g_141423fb8 = 1;
    }
    if (!g_141423fb0)
        return 0xfffffffd;
    struct { Fn f; unsigned __int64 cookie; int r; } s;
    s.f = g_141423fb0;
    s.cookie = 0;
    if (g_14185e460) if (g_14185e460(0x6bb1ee5d, &s.cookie)) ;;
    s.r = s.f(a, b, c, d);
    if (g_14185e468) if (g_14185e468(0x6bb1ee5d, s.cookie, s.r)) ;;
    return s.r;
}
