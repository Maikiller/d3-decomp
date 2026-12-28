typedef unsigned __int64 u64;
typedef int (*Fn)(u64, int, u64);
extern void *(*g_14185e458)(unsigned);
extern int (*g_14185e460)(unsigned, u64 *);
extern int (*g_14185e468)(unsigned, u64, int);
extern void *g_1414237a0;
extern unsigned char g_1414237a8;
int sub_14001a310(u64 a, int b, u64 c)
{
    struct { Fn fn; u64 cookie; int r; } s;
    if (g_14185e458 && !g_1414237a0 && !(int)g_1414237a8) {
        g_1414237a0 = g_14185e458(0x8aac133d);
        g_1414237a8 = 1;
    }
    if (!g_1414237a0)
        return -3;
    s.fn = (Fn)g_1414237a0;
    s.cookie = 0;
    g_14185e460 && g_14185e460(0x8aac133d, &s.cookie);
    s.r = s.fn(a, b, c);
    g_14185e468 && g_14185e468(0x8aac133d, s.cookie, s.r);
    return s.r;
}
