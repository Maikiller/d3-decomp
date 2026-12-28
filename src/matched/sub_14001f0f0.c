typedef unsigned __int64 u64;
typedef int (*Fn)(u64, u64);
extern void *(*g_14185e458)(unsigned);
extern int (*g_14185e460)(unsigned, u64 *);
extern int (*g_14185e468)(unsigned, u64, int);
extern void *g_141424058;
extern unsigned char g_141424060;
int sub_14001f0f0(u64 a, u64 b)
{
    struct { Fn fn; u64 cookie; int r; } s;
    if (g_14185e458 && !g_141424058 && !(int)g_141424060) {
        g_141424058 = g_14185e458(0x76a70e8d);
        g_141424060 = 1;
    }
    if (!g_141424058)
        return -3;
    s.fn = (Fn)g_141424058;
    s.cookie = 0;
    g_14185e460 && g_14185e460(0x76a70e8d, &s.cookie);
    s.r = s.fn(a, b);
    g_14185e468 && g_14185e468(0x76a70e8d, s.cookie, s.r);
    return s.r;
}
