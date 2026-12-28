extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_1414242f8;
extern "C" unsigned char g_141424300;
typedef int (*Fn)(void *a, int b);
extern "C" int sub_140020870(void *a, int b)
{
    if (g_14185e458 && !g_1414242f8 && !g_141424300) {
        g_1414242f8 = g_14185e458(0xf36a668d);
        g_141424300 = 1;
    }
    if (!g_1414242f8)
        return 0xfffffffd;
    struct { Fn f; void *ctx; int r; } s;
    s.f = (Fn)g_1414242f8;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0xf36a668d, &s.ctx);
    s.r = s.f(a, b);
    g_14185e468 && g_14185e468(0xf36a668d, s.ctx, s.r);
    return s.r;
}
