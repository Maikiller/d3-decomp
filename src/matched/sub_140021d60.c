typedef unsigned __int64 u64;
typedef int (*Fn)(u64, u64);
extern void *(*g_14185e458)(unsigned);
extern int (*g_14185e460)(unsigned, u64 *);
extern int (*g_14185e468)(unsigned, u64, int);
extern void *g_141424568;
extern unsigned char g_141424570;
int sub_140021d60(u64 a, u64 b)
{
    struct { Fn fn; u64 cookie; int r; } s;
    if (g_14185e458 && !g_141424568 && !(int)g_141424570) {
        g_141424568 = g_14185e458(0xcb89381d);
        g_141424570 = 1;
    }
    if (!g_141424568)
        return -3;
    s.fn = (Fn)g_141424568;
    s.cookie = 0;
    g_14185e460 && g_14185e460(0xcb89381d, &s.cookie);
    s.r = s.fn(a, b);
    g_14185e468 && g_14185e468(0xcb89381d, s.cookie, s.r);
    return s.r;
}
