typedef int (*F)(void *, void *, void *);
extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141423398;
extern "C" unsigned char g_1414233a0;
extern "C" int sub_140017ea0(void *a, void *b, void *c)
{
    if (g_14185e458 && !g_141423398 && !g_1414233a0) {
        g_141423398 = g_14185e458(0xcde4a28a);
        g_1414233a0 = 1;
    }
    if (!g_141423398)
        return 0xfffffffd;
    struct { F f; void *ctx; int r; } s;
    s.f = (F)g_141423398;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0xcde4a28a, &s.ctx);
    s.r = s.f(a, b, c);
    g_14185e468 && g_14185e468(0xcde4a28a, s.ctx, s.r);
    return s.r;
}
