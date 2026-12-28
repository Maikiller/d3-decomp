typedef unsigned __int64 u64;
typedef int (*Fn)(u64, u64);
extern void *(*g_14185e458)(unsigned);
extern int (*g_14185e460)(unsigned, u64 *);
extern int (*g_14185e468)(unsigned, u64, int);
extern void *g_141423428;
extern unsigned char g_141423430;
int sub_140018380(u64 a, u64 b)
{
    struct { Fn fn; u64 cookie; int r; } s;
    if (g_14185e458 && !g_141423428 && !(int)g_141423430) {
        g_141423428 = g_14185e458(0x3d7a86bb);
        g_141423430 = 1;
    }
    if (!g_141423428)
        return -3;
    s.fn = (Fn)g_141423428;
    s.cookie = 0;
    g_14185e460 && g_14185e460(0x3d7a86bb, &s.cookie);
    s.r = s.fn(a, b);
    g_14185e468 && g_14185e468(0x3d7a86bb, s.cookie, s.r);
    return s.r;
}
