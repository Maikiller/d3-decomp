typedef unsigned __int64 u64;
typedef int (*Fn)(u64, u64);
extern void *(*g_14185e458)(unsigned);
extern int (*g_14185e460)(unsigned, u64 *);
extern int (*g_14185e468)(unsigned, u64, int);
extern void *g_141425120;
extern unsigned char g_141425128;
int sub_1400284a0(u64 a, u64 b)
{
    struct { Fn fn; u64 cookie; int r; } s;
    if (g_14185e458 && !g_141425120 && !(int)g_141425128) {
        g_141425120 = g_14185e458(0xc71f85a6);
        g_141425128 = 1;
    }
    if (!g_141425120)
        return -3;
    s.fn = (Fn)g_141425120;
    s.cookie = 0;
    g_14185e460 && g_14185e460(0xc71f85a6, &s.cookie);
    s.r = s.fn(a, b);
    g_14185e468 && g_14185e468(0xc71f85a6, s.cookie, s.r);
    return s.r;
}
