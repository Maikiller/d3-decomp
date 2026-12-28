typedef unsigned __int64 u64;
typedef int (*Fn)(u64, int, u64);
extern void *(*g_14185e458)(unsigned);
extern int (*g_14185e460)(unsigned, u64 *);
extern int (*g_14185e468)(unsigned, u64, int);
extern void *g_141422e88;
extern unsigned char g_141422e90;
int sub_140015240(u64 a, int b, u64 c)
{
    struct { Fn fn; u64 cookie; int r; } s;
    if (g_14185e458 && !g_141422e88 && !(int)g_141422e90) {
        g_141422e88 = g_14185e458(0xfa13e65a);
        g_141422e90 = 1;
    }
    if (!g_141422e88)
        return -3;
    s.fn = (Fn)g_141422e88;
    s.cookie = 0;
    g_14185e460 && g_14185e460(0xfa13e65a, &s.cookie);
    s.r = s.fn(a, b, c);
    g_14185e468 && g_14185e468(0xfa13e65a, s.cookie, s.r);
    return s.r;
}
