typedef unsigned __int64 U;
typedef int (*Fn)(U, U, U, int);
extern void *(*g_14185e458)(unsigned);
extern int (*g_14185e460)(unsigned, U *);
extern int (*g_14185e468)(unsigned, U, int);
extern void *g_141424688;
extern unsigned char g_141424690;
int sub_1400227d0(U a, U b, U c, int d)
{
    struct { Fn fn; U cookie; int result; } s;
    if (g_14185e458 && !g_141424688 && !(int)g_141424690) {
        g_141424688 = g_14185e458(0x1ecfd263);
        g_141424690 = 1;
    }
    if (!g_141424688) return -3;
    s.fn = (Fn)g_141424688;
    s.cookie = 0;
    g_14185e460 && g_14185e460(0x1ecfd263, &s.cookie);
    s.result = s.fn(a, b, c, d);
    g_14185e468 && g_14185e468(0x1ecfd263, s.cookie, s.result);
    return s.result;
}
