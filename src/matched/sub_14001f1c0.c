typedef unsigned __int64 u64;
typedef int (*Fn)(u64, u64);
extern void *(*g_14185e458)(unsigned);
extern int (*g_14185e460)(unsigned, u64 *);
extern int (*g_14185e468)(unsigned, u64, int);
extern void *g_141424070;
extern unsigned char g_141424078;
int sub_14001f1c0(u64 a, u64 b)
{
    struct { Fn fn; u64 cookie; int r; } s;
    if (g_14185e458 && !g_141424070 && !(int)g_141424078) {
        g_141424070 = g_14185e458(0x2fde12c5);
        g_141424078 = 1;
    }
    if (!g_141424070)
        return -3;
    s.fn = (Fn)g_141424070;
    s.cookie = 0;
    g_14185e460 && g_14185e460(0x2fde12c5, &s.cookie);
    s.r = s.fn(a, b);
    g_14185e468 && g_14185e468(0x2fde12c5, s.cookie, s.r);
    return s.r;
}
