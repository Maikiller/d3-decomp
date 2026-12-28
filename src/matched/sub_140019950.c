extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141423698;
extern "C" unsigned char g_1414236a0;
typedef int (*Fn)(void *a, int b);
extern "C" int sub_140019950(void *a, int b)
{
    if (g_14185e458 && !g_141423698 && !g_1414236a0) {
        g_141423698 = g_14185e458(0xbfdc062c);
        g_1414236a0 = 1;
    }
    if (!g_141423698)
        return 0xfffffffd;
    struct { Fn f; void *ctx; int r; } s;
    s.f = (Fn)g_141423698;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0xbfdc062c, &s.ctx);
    s.r = s.f(a, b);
    g_14185e468 && g_14185e468(0xbfdc062c, s.ctx, s.r);
    return s.r;
}
