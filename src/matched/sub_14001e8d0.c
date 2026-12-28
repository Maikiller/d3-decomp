typedef unsigned __int64 u64;
typedef int (*Fn)(u64, int, u64);
extern void *(*g_14185e458)(unsigned);
extern int (*g_14185e460)(unsigned, u64 *);
extern int (*g_14185e468)(unsigned, u64, int);
extern void *g_141423f68;
extern unsigned char g_141423f70;
int sub_14001e8d0(u64 a, int b, u64 c)
{
    struct { Fn fn; u64 cookie; int r; } s;
    if (g_14185e458 && !g_141423f68 && !(int)g_141423f70) {
        g_141423f68 = g_14185e458(0xca36a3ab);
        g_141423f70 = 1;
    }
    if (!g_141423f68)
        return -3;
    s.fn = (Fn)g_141423f68;
    s.cookie = 0;
    g_14185e460 && g_14185e460(0xca36a3ab, &s.cookie);
    s.r = s.fn(a, b, c);
    g_14185e468 && g_14185e468(0xca36a3ab, s.cookie, s.r);
    return s.r;
}
