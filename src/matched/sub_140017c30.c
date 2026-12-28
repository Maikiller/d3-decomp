typedef int (*F)(void *, void *, void *);
extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141423350;
extern "C" unsigned char g_141423358;
extern "C" int sub_140017c30(void *a, void *b, void *c)
{
    if (g_14185e458 && !g_141423350 && !g_141423358) {
        g_141423350 = g_14185e458(0x80c9fd3b);
        g_141423358 = 1;
    }
    if (!g_141423350)
        return 0xfffffffd;
    struct { F f; void *ctx; int r; } s;
    s.f = (F)g_141423350;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0x80c9fd3b, &s.ctx);
    s.r = s.f(a, b, c);
    g_14185e468 && g_14185e468(0x80c9fd3b, s.ctx, s.r);
    return s.r;
}
