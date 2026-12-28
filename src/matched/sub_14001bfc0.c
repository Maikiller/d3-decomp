typedef unsigned __int64 u64;
typedef int (*Fn)(u64, int, u64);
extern void *(*g_14185e458)(unsigned);
extern int (*g_14185e460)(unsigned, u64 *);
extern int (*g_14185e468)(unsigned, u64, int);
extern void *g_141423ab8;
extern unsigned char g_141423ac0;
int sub_14001bfc0(u64 a, int b, u64 c)
{
    struct { Fn fn; u64 cookie; int r; } s;
    if (g_14185e458 && !g_141423ab8 && !(int)g_141423ac0) {
        g_141423ab8 = g_14185e458(0xe83d6456);
        g_141423ac0 = 1;
    }
    if (!g_141423ab8)
        return -3;
    s.fn = (Fn)g_141423ab8;
    s.cookie = 0;
    g_14185e460 && g_14185e460(0xe83d6456, &s.cookie);
    s.r = s.fn(a, b, c);
    g_14185e468 && g_14185e468(0xe83d6456, s.cookie, s.r);
    return s.r;
}
