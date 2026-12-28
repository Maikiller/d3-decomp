typedef int (*F)(void *, int, void *, void *, void *, int);
extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141424ce8;
extern "C" unsigned char g_141424cf0;
extern "C" int sub_140026000(void *a, int b, void *c, void *d, void *e, int f)
{
    if (g_14185e458 && !g_141424ce8 && !g_141424cf0) {
        g_141424ce8 = g_14185e458(0xd4974572);
        g_141424cf0 = 1;
    }
    if (!g_141424ce8)
        return 0xfffffffd;
    struct { F f; void *ctx; int r; } s;
    s.f = (F)g_141424ce8;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0xd4974572, &s.ctx);
    s.r = s.f(a, b, c, d, e, f);
    g_14185e468 && g_14185e468(0xd4974572, s.ctx, s.r);
    return s.r;
}
