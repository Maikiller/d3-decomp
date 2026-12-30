extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_1414238f0;
extern "C" unsigned char g_1414238f8;
typedef int (*Fn)(void *, int, float, float);
extern "C" int sub_14001b040(void *a, int b, float c, float d)
{
    if (g_14185e458 && !g_1414238f0 && !g_1414238f8) {
        g_1414238f0 = g_14185e458(0x7aaf7a04);
        g_1414238f8 = 1;
    }
    if (!g_1414238f0)
        return 0xfffffffd;
    struct { Fn f; void *ctx; int r; } s;
    s.f = (Fn)g_1414238f0;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0x7aaf7a04, &s.ctx);
    s.r = s.f(a, b, c, d);
    g_14185e468 && g_14185e468(0x7aaf7a04, s.ctx, s.r);
    return s.r;
}
