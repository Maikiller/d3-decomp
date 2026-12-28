typedef int (*F)(void *, void *, void *);
extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_1414254e0;
extern "C" unsigned char g_1414254e8;
extern "C" int sub_14002a520(void *a, void *b, void *c)
{
    if (g_14185e458 && !g_1414254e0 && !g_1414254e8) {
        g_1414254e0 = g_14185e458(0x7e4a9a0b);
        g_1414254e8 = 1;
    }
    if (!g_1414254e0)
        return 0xfffffffd;
    struct { F f; void *ctx; int r; } s;
    s.f = (F)g_1414254e0;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0x7e4a9a0b, &s.ctx);
    s.r = s.f(a, b, c);
    g_14185e468 && g_14185e468(0x7e4a9a0b, s.ctx, s.r);
    return s.r;
}
