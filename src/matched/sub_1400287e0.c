typedef unsigned __int64 U;
typedef int (*Fn)(U, U, U, int);
extern void *(*g_14185e458)(unsigned);
extern int (*g_14185e460)(unsigned, U *);
extern int (*g_14185e468)(unsigned, U, int);
extern void *g_141425180;
extern unsigned char g_141425188;
int sub_1400287e0(U a, U b, U c, int d)
{
    struct { Fn fn; U cookie; int result; } s;
    if (g_14185e458 && !g_141425180 && !(int)g_141425188) {
        g_141425180 = g_14185e458(0x1bc21b66);
        g_141425188 = 1;
    }
    if (!g_141425180) return -3;
    s.fn = (Fn)g_141425180;
    s.cookie = 0;
    g_14185e460 && g_14185e460(0x1bc21b66, &s.cookie);
    s.result = s.fn(a, b, c, d);
    g_14185e468 && g_14185e468(0x1bc21b66, s.cookie, s.result);
    return s.result;
}
