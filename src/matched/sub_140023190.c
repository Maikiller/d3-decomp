typedef unsigned __int64 u64;
typedef int (*Fn)(u64, u64);
extern void *(*g_14185e458)(unsigned);
extern int (*g_14185e460)(unsigned, u64 *);
extern int (*g_14185e468)(unsigned, u64, int);
extern void *g_1414247a8;
extern unsigned char g_1414247b0;
int sub_140023190(u64 a, u64 b)
{
    struct { Fn fn; u64 cookie; int r; } s;
    if (g_14185e458 && !g_1414247a8 && !(int)g_1414247b0) {
        g_1414247a8 = g_14185e458(0xf4c2f8cc);
        g_1414247b0 = 1;
    }
    if (!g_1414247a8)
        return -3;
    s.fn = (Fn)g_1414247a8;
    s.cookie = 0;
    g_14185e460 && g_14185e460(0xf4c2f8cc, &s.cookie);
    s.r = s.fn(a, b);
    g_14185e468 && g_14185e468(0xf4c2f8cc, s.cookie, s.r);
    return s.r;
}
