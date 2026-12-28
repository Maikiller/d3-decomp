typedef unsigned __int64 u64;
typedef int (*Fn)(u64, int, u64);
extern void *(*g_14185e458)(unsigned);
extern int (*g_14185e460)(unsigned, u64 *);
extern int (*g_14185e468)(unsigned, u64, int);
extern void *g_141422fc0;
extern unsigned char g_141422fc8;
int sub_140015d10(u64 a, int b, u64 c)
{
    struct { Fn fn; u64 cookie; int r; } s;
    if (g_14185e458 && !g_141422fc0 && !(int)g_141422fc8) {
        g_141422fc0 = g_14185e458(0x4085de45);
        g_141422fc8 = 1;
    }
    if (!g_141422fc0)
        return -3;
    s.fn = (Fn)g_141422fc0;
    s.cookie = 0;
    g_14185e460 && g_14185e460(0x4085de45, &s.cookie);
    s.r = s.fn(a, b, c);
    g_14185e468 && g_14185e468(0x4085de45, s.cookie, s.r);
    return s.r;
}
