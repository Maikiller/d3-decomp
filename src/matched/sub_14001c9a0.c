typedef unsigned __int64 u64;
typedef int (*Fn)(u64, u64);
extern void *(*g_14185e458)(unsigned);
extern int (*g_14185e460)(unsigned, u64 *);
extern int (*g_14185e468)(unsigned, u64, int);
extern void *g_141423bd8;
extern unsigned char g_141423be0;
int sub_14001c9a0(u64 a, u64 b)
{
    struct { Fn fn; u64 cookie; int r; } s;
    if (g_14185e458 && !g_141423bd8 && !(int)g_141423be0) {
        g_141423bd8 = g_14185e458(0xe4715417);
        g_141423be0 = 1;
    }
    if (!g_141423bd8)
        return -3;
    s.fn = (Fn)g_141423bd8;
    s.cookie = 0;
    g_14185e460 && g_14185e460(0xe4715417, &s.cookie);
    s.r = s.fn(a, b);
    g_14185e468 && g_14185e468(0xe4715417, s.cookie, s.r);
    return s.r;
}
