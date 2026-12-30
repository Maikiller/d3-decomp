extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141423710;
extern "C" unsigned char g_141423718;
typedef int (*Fn)(void *, void *, void *, void *, void *, int);
extern "C" int sub_140019d70(void *a, void *b, void *c, void *d, void *e, int f)
{
    if (g_14185e458 && !g_141423710 && !g_141423718) {
        g_141423710 = g_14185e458(0xaeaecd41);
        g_141423718 = 1;
    }
    if (!g_141423710)
        return 0xfffffffd;
    struct { Fn f; void *ctx; int r; } s;
    s.f = (Fn)g_141423710;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0xaeaecd41, &s.ctx);
    s.r = s.f(a, b, c, d, e, f);
    g_14185e468 && g_14185e468(0xaeaecd41, s.ctx, s.r);
    return s.r;
}
