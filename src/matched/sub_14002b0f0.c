typedef unsigned __int64 u64;
typedef int (*Fn)(u64, u64);
extern void *(*g_14185e458)(unsigned);
extern int (*g_14185e460)(unsigned, u64 *);
extern int (*g_14185e468)(unsigned, u64, int);
extern void *g_141425630;
extern unsigned char g_141425638;
int sub_14002b0f0(u64 a, u64 b)
{
    struct { Fn fn; u64 cookie; int r; } s;
    if (g_14185e458 && !g_141425630 && !(int)g_141425638) {
        g_141425630 = g_14185e458(0xcb7309cd);
        g_141425638 = 1;
    }
    if (!g_141425630)
        return -3;
    s.fn = (Fn)g_141425630;
    s.cookie = 0;
    g_14185e460 && g_14185e460(0xcb7309cd, &s.cookie);
    s.r = s.fn(a, b);
    g_14185e468 && g_14185e468(0xcb7309cd, s.cookie, s.r);
    return s.r;
}
