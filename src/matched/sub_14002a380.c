typedef int (*F)(void *, void *, void *);
extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_1414254b0;
extern "C" unsigned char g_1414254b8;
extern "C" int sub_14002a380(void *a, void *b, void *c)
{
    if (g_14185e458 && !g_1414254b0 && !g_1414254b8) {
        g_1414254b0 = g_14185e458(0x61cd6fd6);
        g_1414254b8 = 1;
    }
    if (!g_1414254b0)
        return 0xfffffffd;
    struct { F f; void *ctx; int r; } s;
    s.f = (F)g_1414254b0;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0x61cd6fd6, &s.ctx);
    s.r = s.f(a, b, c);
    g_14185e468 && g_14185e468(0x61cd6fd6, s.ctx, s.r);
    return s.r;
}
