typedef unsigned __int64 u64;
typedef int (*Fn)(u64, int, u64);
extern void *(*g_14185e458)(unsigned);
extern int (*g_14185e460)(unsigned, u64 *);
extern int (*g_14185e468)(unsigned, u64, int);
extern void *g_141423110;
extern unsigned char g_141423118;
int sub_1400168d0(u64 a, int b, u64 c)
{
    struct { Fn fn; u64 cookie; int r; } s;
    if (g_14185e458 && !g_141423110 && !(int)g_141423118) {
        g_141423110 = g_14185e458(0x5d19bca4);
        g_141423118 = 1;
    }
    if (!g_141423110)
        return -3;
    s.fn = (Fn)g_141423110;
    s.cookie = 0;
    g_14185e460 && g_14185e460(0x5d19bca4, &s.cookie);
    s.r = s.fn(a, b, c);
    g_14185e468 && g_14185e468(0x5d19bca4, s.cookie, s.r);
    return s.r;
}
