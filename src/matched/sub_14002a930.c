typedef int (*F)(void *, void *, void *);
extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141425558;
extern "C" unsigned char g_141425560;
extern "C" int sub_14002a930(void *a, void *b, void *c)
{
    if (g_14185e458 && !g_141425558 && !g_141425560) {
        g_141425558 = g_14185e458(0x2c694bc6);
        g_141425560 = 1;
    }
    if (!g_141425558)
        return 0xfffffffd;
    struct { F f; void *ctx; int r; } s;
    s.f = (F)g_141425558;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0x2c694bc6, &s.ctx);
    s.r = s.f(a, b, c);
    g_14185e468 && g_14185e468(0x2c694bc6, s.ctx, s.r);
    return s.r;
}
