#pragma optimize("", off)
typedef void *(*Query)(unsigned);
typedef int (*Fn)(void *, void *, int, void *, void *);
extern "C" Query g_14185e458;
extern "C" int (*g_14185e460)(unsigned, unsigned __int64 *);
extern "C" int (*g_14185e468)(unsigned, unsigned __int64, int);
extern "C" Fn g_1414235d8;
extern "C" unsigned char g_1414235e0;
extern "C" int sub_140019270(void *a, void *b, int c, void *d, void *e)
{
    if (g_14185e458 && !g_1414235d8 && !g_1414235e0) {
        g_1414235d8 = (Fn)g_14185e458(0x7c20c5be);
        g_1414235e0 = 1;
    }
    if (!g_1414235d8)
        return 0xfffffffd;
    struct { Fn f; unsigned __int64 cookie; int r; } s;
    s.f = g_1414235d8;
    s.cookie = 0;
    g_14185e460 && g_14185e460(0x7c20c5be, &s.cookie);
    s.r = s.f(a, b, c, d, e);
    g_14185e468 && g_14185e468(0x7c20c5be, s.cookie, s.r);
    return s.r;
}
