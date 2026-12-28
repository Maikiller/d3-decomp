typedef unsigned __int64 u64;
typedef int (*Fn)(u64, u64);
extern void *(*g_14185e458)(unsigned);
extern int (*g_14185e460)(unsigned, u64 *);
extern int (*g_14185e468)(unsigned, u64, int);
extern void *g_141424da8;
extern unsigned char g_141424db0;
int sub_140026700(u64 a, u64 b)
{
    struct { Fn fn; u64 cookie; int r; } s;
    if (g_14185e458 && !g_141424da8 && !(int)g_141424db0) {
        g_141424da8 = g_14185e458(0xe6ce4f1);
        g_141424db0 = 1;
    }
    if (!g_141424da8)
        return -3;
    s.fn = (Fn)g_141424da8;
    s.cookie = 0;
    g_14185e460 && g_14185e460(0xe6ce4f1, &s.cookie);
    s.r = s.fn(a, b);
    g_14185e468 && g_14185e468(0xe6ce4f1, s.cookie, s.r);
    return s.r;
}
