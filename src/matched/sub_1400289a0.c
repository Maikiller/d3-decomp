typedef int (*F)(void *, unsigned char);
extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_1414251b0;
extern "C" unsigned char g_1414251b8;
extern "C" int sub_1400289a0(void *a, unsigned char b)
{
    if (g_14185e458 && !g_1414251b0 && !g_1414251b8) {
        g_1414251b0 = g_14185e458(0xa776e8db);
        g_1414251b8 = 1;
    }
    if (!g_1414251b0)
        return 0xfffffffd;
    struct { F f; void *ctx; int r; } s;
    s.f = (F)g_1414251b0;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0xa776e8db, &s.ctx);
    s.r = s.f(a, b);
    g_14185e468 && g_14185e468(0xa776e8db, s.ctx, s.r);
    return s.r;
}
