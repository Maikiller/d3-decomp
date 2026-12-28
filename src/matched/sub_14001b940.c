typedef unsigned __int64 u64;
typedef int (*Fn)(u64, u64);
extern void *(*g_14185e458)(unsigned);
extern int (*g_14185e460)(unsigned, u64 *);
extern int (*g_14185e468)(unsigned, u64, int);
extern void *g_1414239f8;
extern unsigned char g_141423a00;
int sub_14001b940(u64 a, u64 b)
{
    struct { Fn fn; u64 cookie; int r; } s;
    if (g_14185e458 && !g_1414239f8 && !(int)g_141423a00) {
        g_1414239f8 = g_14185e458(0x7d554f8e);
        g_141423a00 = 1;
    }
    if (!g_1414239f8)
        return -3;
    s.fn = (Fn)g_1414239f8;
    s.cookie = 0;
    g_14185e460 && g_14185e460(0x7d554f8e, &s.cookie);
    s.r = s.fn(a, b);
    g_14185e468 && g_14185e468(0x7d554f8e, s.cookie, s.r);
    return s.r;
}
