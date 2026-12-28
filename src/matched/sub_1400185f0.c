typedef unsigned __int64 u64;
typedef int (*Fn)(u64, u64);
extern void *(*g_14185e458)(unsigned);
extern int (*g_14185e460)(unsigned, u64 *);
extern int (*g_14185e468)(unsigned, u64, int);
extern void *g_141423470;
extern unsigned char g_141423478;
int sub_1400185f0(u64 a, u64 b)
{
    struct { Fn fn; u64 cookie; int r; } s;
    if (g_14185e458 && !g_141423470 && !(int)g_141423478) {
        g_141423470 = g_14185e458(0xfc5a155b);
        g_141423478 = 1;
    }
    if (!g_141423470)
        return -3;
    s.fn = (Fn)g_141423470;
    s.cookie = 0;
    g_14185e460 && g_14185e460(0xfc5a155b, &s.cookie);
    s.r = s.fn(a, b);
    g_14185e468 && g_14185e468(0xfc5a155b, s.cookie, s.r);
    return s.r;
}
