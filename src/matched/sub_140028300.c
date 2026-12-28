typedef unsigned __int64 u64;
typedef int (*Fn)(u64, int, u64);
extern void *(*g_14185e458)(unsigned);
extern int (*g_14185e460)(unsigned, u64 *);
extern int (*g_14185e468)(unsigned, u64, int);
extern void *g_1414250f0;
extern unsigned char g_1414250f8;
int sub_140028300(u64 a, int b, u64 c)
{
    struct { Fn fn; u64 cookie; int r; } s;
    if (g_14185e458 && !g_1414250f0 && !(int)g_1414250f8) {
        g_1414250f0 = g_14185e458(0x5ac7f8e5);
        g_1414250f8 = 1;
    }
    if (!g_1414250f0)
        return -3;
    s.fn = (Fn)g_1414250f0;
    s.cookie = 0;
    g_14185e460 && g_14185e460(0x5ac7f8e5, &s.cookie);
    s.r = s.fn(a, b, c);
    g_14185e468 && g_14185e468(0x5ac7f8e5, s.cookie, s.r);
    return s.r;
}
