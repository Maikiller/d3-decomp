typedef int (*F)(void *, void *, void *);
extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141425210;
extern "C" unsigned char g_141425218;
extern "C" int sub_140028d00(void *a, void *b, void *c)
{
    if (g_14185e458 && !g_141425210 && !g_141425218) {
        g_141425210 = g_14185e458(0x5995410d);
        g_141425218 = 1;
    }
    if (!g_141425210)
        return 0xfffffffd;
    struct { F f; void *ctx; int r; } s;
    s.f = (F)g_141425210;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0x5995410d, &s.ctx);
    s.r = s.f(a, b, c);
    g_14185e468 && g_14185e468(0x5995410d, s.ctx, s.r);
    return s.r;
}
