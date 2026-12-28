typedef unsigned __int64 u64;
typedef int (*Fn)(u64, u64);
extern void *(*g_14185e458)(unsigned);
extern int (*g_14185e460)(unsigned, u64 *);
extern int (*g_14185e468)(unsigned, u64, int);
extern void *g_141425600;
extern unsigned char g_141425608;
int sub_14002af50(u64 a, u64 b)
{
    struct { Fn fn; u64 cookie; int r; } s;
    if (g_14185e458 && !g_141425600 && !(int)g_141425608) {
        g_141425600 = g_14185e458(0xf020614a);
        g_141425608 = 1;
    }
    if (!g_141425600)
        return -3;
    s.fn = (Fn)g_141425600;
    s.cookie = 0;
    g_14185e460 && g_14185e460(0xf020614a, &s.cookie);
    s.r = s.fn(a, b);
    g_14185e468 && g_14185e468(0xf020614a, s.cookie, s.r);
    return s.r;
}
