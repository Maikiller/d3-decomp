extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141423200;
extern "C" unsigned char g_141423208;
typedef int (*Fn)(int, int, int, void *, void *);
extern "C" int sub_1400170c0(int a, int b, int c, void *d, void *e)
{
    if (g_14185e458 && !g_141423200 && !g_141423208) {
        g_141423200 = g_14185e458(0x71329df3);
        g_141423208 = 1;
    }
    if (!g_141423200)
        return 0xfffffffd;
    struct { Fn f; void *ctx; int r; } s;
    s.f = (Fn)g_141423200;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0x71329df3, &s.ctx);
    s.r = s.f(a, b, c, d, e);
    g_14185e468 && g_14185e468(0x71329df3, s.ctx, s.r);
    return s.r;
}
