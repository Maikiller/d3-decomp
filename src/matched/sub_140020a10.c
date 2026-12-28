typedef int (*F)(void *, void *, int);
extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141424328;
extern "C" unsigned char g_141424330;
extern "C" int sub_140020a10(void *a, void *b, int c)
{
    if (g_14185e458 && !g_141424328 && !g_141424330) {
        g_141424328 = g_14185e458(0x957d7b6);
        g_141424330 = 1;
    }
    if (!g_141424328)
        return 0xfffffffd;
    struct { F f; void *ctx; int r; } s;
    s.f = (F)g_141424328;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0x957d7b6, &s.ctx);
    s.r = s.f(a, b, c);
    g_14185e468 && g_14185e468(0x957d7b6, s.ctx, s.r);
    return s.r;
}
