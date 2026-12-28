typedef unsigned __int64 u64;
typedef int (*Fn)(u64, int, u64);
extern void *(*g_14185e458)(unsigned);
extern int (*g_14185e460)(unsigned, u64 *);
extern int (*g_14185e468)(unsigned, u64, int);
extern void *g_141423980;
extern unsigned char g_141423988;
int sub_14001b530(u64 a, int b, u64 c)
{
    struct { Fn fn; u64 cookie; int r; } s;
    if (g_14185e458 && !g_141423980 && !(int)g_141423988) {
        g_141423980 = g_14185e458(0xeb7af173);
        g_141423988 = 1;
    }
    if (!g_141423980)
        return -3;
    s.fn = (Fn)g_141423980;
    s.cookie = 0;
    g_14185e460 && g_14185e460(0xeb7af173, &s.cookie);
    s.r = s.fn(a, b, c);
    g_14185e468 && g_14185e468(0xeb7af173, s.cookie, s.r);
    return s.r;
}
