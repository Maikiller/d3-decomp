typedef unsigned __int64 u64;
typedef int (*Fn)(u64, int, u64);
extern void *(*g_14185e458)(unsigned);
extern int (*g_14185e460)(unsigned, u64 *);
extern int (*g_14185e468)(unsigned, u64, int);
extern void *g_141425048;
extern unsigned char g_141425050;
int sub_140027d60(u64 a, int b, u64 c)
{
    struct { Fn fn; u64 cookie; int r; } s;
    if (g_14185e458 && !g_141425048 && !(int)g_141425050) {
        g_141425048 = g_14185e458(0x8f2bab4);
        g_141425050 = 1;
    }
    if (!g_141425048)
        return -3;
    s.fn = (Fn)g_141425048;
    s.cookie = 0;
    g_14185e460 && g_14185e460(0x8f2bab4, &s.cookie);
    s.r = s.fn(a, b, c);
    g_14185e468 && g_14185e468(0x8f2bab4, s.cookie, s.r);
    return s.r;
}
