#pragma optimize("", off)
typedef void *(*Query)(unsigned);
typedef int (*Fn)(void *, void *, int, void *, void *);
extern "C" Query g_14185e458;
extern "C" int (*g_14185e460)(unsigned, unsigned __int64 *);
extern "C" int (*g_14185e468)(unsigned, unsigned __int64, int);
extern "C" Fn g_1414255e8;
extern "C" unsigned char g_1414255f0;
extern "C" int sub_14002ae60(void *a, void *b, int c, void *d, void *e)
{
    if (g_14185e458 && !g_1414255e8 && !g_1414255f0) {
        g_1414255e8 = (Fn)g_14185e458(0xae3039da);
        g_1414255f0 = 1;
    }
    if (!g_1414255e8)
        return 0xfffffffd;
    struct { Fn f; unsigned __int64 cookie; int r; } s;
    s.f = g_1414255e8;
    s.cookie = 0;
    g_14185e460 && g_14185e460(0xae3039da, &s.cookie);
    s.r = s.f(a, b, c, d, e);
    g_14185e468 && g_14185e468(0xae3039da, s.cookie, s.r);
    return s.r;
}
