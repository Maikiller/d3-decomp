typedef int (*F)(void *, void *, void *);
extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_1414252b8;
extern "C" unsigned char g_1414252c0;
extern "C" int sub_1400292d0(void *a, void *b, void *c)
{
    if (g_14185e458 && !g_1414252b8 && !g_1414252c0) {
        g_1414252b8 = g_14185e458(0x9bb9d68f);
        g_1414252c0 = 1;
    }
    if (!g_1414252b8)
        return 0xfffffffd;
    struct { F f; void *ctx; int r; } s;
    s.f = (F)g_1414252b8;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0x9bb9d68f, &s.ctx);
    s.r = s.f(a, b, c);
    g_14185e468 && g_14185e468(0x9bb9d68f, s.ctx, s.r);
    return s.r;
}
