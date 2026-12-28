typedef unsigned __int64 u64;
typedef int (*Fn)(u64, int, u64);
extern void *(*g_14185e458)(unsigned);
extern int (*g_14185e460)(unsigned, u64 *);
extern int (*g_14185e468)(unsigned, u64, int);
extern void *g_1414254f8;
extern unsigned char g_141425500;
int sub_14002a5f0(u64 a, int b, u64 c)
{
    struct { Fn fn; u64 cookie; int r; } s;
    if (g_14185e458 && !g_1414254f8 && !(int)g_141425500) {
        g_1414254f8 = g_14185e458(0xbc371ee0);
        g_141425500 = 1;
    }
    if (!g_1414254f8)
        return -3;
    s.fn = (Fn)g_1414254f8;
    s.cookie = 0;
    g_14185e460 && g_14185e460(0xbc371ee0, &s.cookie);
    s.r = s.fn(a, b, c);
    g_14185e468 && g_14185e468(0xbc371ee0, s.cookie, s.r);
    return s.r;
}
