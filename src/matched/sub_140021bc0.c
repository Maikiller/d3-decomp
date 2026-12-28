typedef unsigned __int64 u64;
typedef int (*Fn)(u64, u64);
extern void *(*g_14185e458)(unsigned);
extern int (*g_14185e460)(unsigned, u64 *);
extern int (*g_14185e468)(unsigned, u64, int);
extern void *g_141424538;
extern unsigned char g_141424540;
int sub_140021bc0(u64 a, u64 b)
{
    struct { Fn fn; u64 cookie; int r; } s;
    if (g_14185e458 && !g_141424538 && !(int)g_141424540) {
        g_141424538 = g_14185e458(0x8e1f8cfe);
        g_141424540 = 1;
    }
    if (!g_141424538)
        return -3;
    s.fn = (Fn)g_141424538;
    s.cookie = 0;
    g_14185e460 && g_14185e460(0x8e1f8cfe, &s.cookie);
    s.r = s.fn(a, b);
    g_14185e468 && g_14185e468(0x8e1f8cfe, s.cookie, s.r);
    return s.r;
}
