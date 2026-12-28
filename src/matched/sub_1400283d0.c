typedef unsigned __int64 u64;
typedef int (*Fn)(u64, u64);
extern void *(*g_14185e458)(unsigned);
extern int (*g_14185e460)(unsigned, u64 *);
extern int (*g_14185e468)(unsigned, u64, int);
extern void *g_141425108;
extern unsigned char g_141425110;
int sub_1400283d0(u64 a, u64 b)
{
    struct { Fn fn; u64 cookie; int r; } s;
    if (g_14185e458 && !g_141425108 && !(int)g_141425110) {
        g_141425108 = g_14185e458(0xca1ddaf3);
        g_141425110 = 1;
    }
    if (!g_141425108)
        return -3;
    s.fn = (Fn)g_141425108;
    s.cookie = 0;
    g_14185e460 && g_14185e460(0xca1ddaf3, &s.cookie);
    s.r = s.fn(a, b);
    g_14185e468 && g_14185e468(0xca1ddaf3, s.cookie, s.r);
    return s.r;
}
