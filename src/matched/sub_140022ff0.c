typedef int (*F)(void *, void *, void *);
extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141424778;
extern "C" unsigned char g_141424780;
extern "C" int sub_140022ff0(void *a, void *b, void *c)
{
    if (g_14185e458 && !g_141424778 && !g_141424780) {
        g_141424778 = g_14185e458(0x65b1c5f5);
        g_141424780 = 1;
    }
    if (!g_141424778)
        return 0xfffffffd;
    struct { F f; void *ctx; int r; } s;
    s.f = (F)g_141424778;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0x65b1c5f5, &s.ctx);
    s.r = s.f(a, b, c);
    g_14185e468 && g_14185e468(0x65b1c5f5, s.ctx, s.r);
    return s.r;
}
