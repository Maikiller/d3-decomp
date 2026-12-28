extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141423578;
extern "C" unsigned char g_141423580;
typedef int (*Fn)(void *, int, int, void *);
extern "C" int sub_140018f20(void *a, int b, int c, void *d)
{
    if (g_14185e458 && !g_141423578 && !g_141423580) {
        g_141423578 = g_14185e458(0x2bbda32e);
        g_141423580 = 1;
    }
    if (!g_141423578)
        return 0xfffffffd;
    struct { Fn f; void *ctx; int r; } s;
    s.f = (Fn)g_141423578;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0x2bbda32e, &s.ctx);
    s.r = s.f(a, b, c, d);
    g_14185e468 && g_14185e468(0x2bbda32e, s.ctx, s.r);
    return s.r;
}
