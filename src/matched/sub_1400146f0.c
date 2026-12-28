typedef unsigned __int64 u64;
typedef int (*Fn)(u64, u64);
extern void *(*g_14185e458)(unsigned);
extern int (*g_14185e460)(unsigned, u64 *);
extern int (*g_14185e468)(unsigned, u64, int);
extern void *g_141422d38;
extern unsigned char g_141422d40;
int sub_1400146f0(u64 a, u64 b)
{
    struct { Fn fn; u64 cookie; int r; } s;
    if (g_14185e458 && !g_141422d38 && !(int)g_141422d40) {
        g_141422d38 = g_14185e458(0x63f9799e);
        g_141422d40 = 1;
    }
    if (!g_141422d38)
        return -3;
    s.fn = (Fn)g_141422d38;
    s.cookie = 0;
    g_14185e460 && g_14185e460(0x63f9799e, &s.cookie);
    s.r = s.fn(a, b);
    g_14185e468 && g_14185e468(0x63f9799e, s.cookie, s.r);
    return s.r;
}
