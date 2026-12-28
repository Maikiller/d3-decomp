typedef unsigned __int64 u64;
typedef int (*Fn)(u64, int, u64);
extern void *(*g_14185e458)(unsigned);
extern int (*g_14185e460)(unsigned, u64 *);
extern int (*g_14185e468)(unsigned, u64, int);
extern void *g_141424280;
extern unsigned char g_141424288;
int sub_140020440(u64 a, int b, u64 c)
{
    struct { Fn fn; u64 cookie; int r; } s;
    if (g_14185e458 && !g_141424280 && !(int)g_141424288) {
        g_141424280 = g_14185e458(0x61d7b624);
        g_141424288 = 1;
    }
    if (!g_141424280)
        return -3;
    s.fn = (Fn)g_141424280;
    s.cookie = 0;
    g_14185e460 && g_14185e460(0x61d7b624, &s.cookie);
    s.r = s.fn(a, b, c);
    g_14185e468 && g_14185e468(0x61d7b624, s.cookie, s.r);
    return s.r;
}
