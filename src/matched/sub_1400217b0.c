typedef unsigned __int64 u64;
typedef int (*Fn)(u64, u64);
extern void *(*g_14185e458)(unsigned);
extern int (*g_14185e460)(unsigned, u64 *);
extern int (*g_14185e468)(unsigned, u64, int);
extern void *g_1414244c0;
extern unsigned char g_1414244c8;
int sub_1400217b0(u64 a, u64 b)
{
    struct { Fn fn; u64 cookie; int r; } s;
    if (g_14185e458 && !g_1414244c0 && !(int)g_1414244c8) {
        g_1414244c0 = g_14185e458(0x4feeb498);
        g_1414244c8 = 1;
    }
    if (!g_1414244c0)
        return -3;
    s.fn = (Fn)g_1414244c0;
    s.cookie = 0;
    g_14185e460 && g_14185e460(0x4feeb498, &s.cookie);
    s.r = s.fn(a, b);
    g_14185e468 && g_14185e468(0x4feeb498, s.cookie, s.r);
    return s.r;
}
