#pragma optimize("", off)
typedef void *(*Query)(unsigned);
typedef int (*Fn)(void *, int, void *, void *);
extern "C" Query g_14185e458;
extern "C" int (*g_14185e460)(unsigned, unsigned __int64 *);
extern "C" int (*g_14185e468)(unsigned, unsigned __int64, int);
extern "C" Fn g_1414234b8;
extern "C" unsigned char g_1414234c0;
extern "C" int sub_1400188b0(void *a, int b, void *c, void *d)
{
    if (g_14185e458 && !g_1414234b8 && !g_1414234c0) {
        g_1414234b8 = (Fn)g_14185e458(0x13c7112e);
        g_1414234c0 = 1;
    }
    if (!g_1414234b8)
        return 0xfffffffd;
    struct { Fn f; unsigned __int64 cookie; int r; } s;
    s.f = g_1414234b8;
    s.cookie = 0;
    if (g_14185e460) if (g_14185e460(0x13c7112e, &s.cookie)) ;;
    s.r = s.f(a, b, c, d);
    if (g_14185e468) if (g_14185e468(0x13c7112e, s.cookie, s.r)) ;;
    return s.r;
}
