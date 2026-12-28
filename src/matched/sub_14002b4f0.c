typedef int (*F)(void *, void *, int);
extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_1414256a8;
extern "C" unsigned char g_1414256b0;
extern "C" int sub_14002b4f0(void *a, void *b, int c)
{
    if (g_14185e458 && !g_1414256a8 && !g_1414256b0) {
        g_1414256a8 = g_14185e458(0x53f0381e);
        g_1414256b0 = 1;
    }
    if (!g_1414256a8)
        return 0xfffffffd;
    struct { F f; void *ctx; int r; } s;
    s.f = (F)g_1414256a8;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0x53f0381e, &s.ctx);
    s.r = s.f(a, b, c);
    g_14185e468 && g_14185e468(0x53f0381e, s.ctx, s.r);
    return s.r;
}
