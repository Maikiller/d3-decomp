typedef unsigned __int64 u64;
typedef int (*Fn)(u64, u64);
extern void *(*g_14185e458)(unsigned);
extern int (*g_14185e460)(unsigned, u64 *);
extern int (*g_14185e468)(unsigned, u64, int);
extern void *g_1414250a8;
extern unsigned char g_1414250b0;
int sub_140028090(u64 a, u64 b)
{
    struct { Fn fn; u64 cookie; int r; } s;
    if (g_14185e458 && !g_1414250a8 && !(int)g_1414250b0) {
        g_1414250a8 = g_14185e458(0x11abccf8);
        g_1414250b0 = 1;
    }
    if (!g_1414250a8)
        return -3;
    s.fn = (Fn)g_1414250a8;
    s.cookie = 0;
    g_14185e460 && g_14185e460(0x11abccf8, &s.cookie);
    s.r = s.fn(a, b);
    g_14185e468 && g_14185e468(0x11abccf8, s.cookie, s.r);
    return s.r;
}
