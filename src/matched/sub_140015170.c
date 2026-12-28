typedef unsigned __int64 u64;
typedef int (*Fn)(u64, int, u64);
extern void *(*g_14185e458)(unsigned);
extern int (*g_14185e460)(unsigned, u64 *);
extern int (*g_14185e468)(unsigned, u64, int);
extern void *g_141422e70;
extern unsigned char g_141422e78;
int sub_140015170(u64 a, int b, u64 c)
{
    struct { Fn fn; u64 cookie; int r; } s;
    if (g_14185e458 && !g_141422e70 && !(int)g_141422e78) {
        g_141422e70 = g_14185e458(0xc64ff367);
        g_141422e78 = 1;
    }
    if (!g_141422e70)
        return -3;
    s.fn = (Fn)g_141422e70;
    s.cookie = 0;
    g_14185e460 && g_14185e460(0xc64ff367, &s.cookie);
    s.r = s.fn(a, b, c);
    g_14185e468 && g_14185e468(0xc64ff367, s.cookie, s.r);
    return s.r;
}
