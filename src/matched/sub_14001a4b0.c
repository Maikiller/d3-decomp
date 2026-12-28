extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_1414237d0;
extern "C" unsigned char g_1414237d8;
typedef int (*Fn)(void *a, int b);
extern "C" int sub_14001a4b0(void *a, int b)
{
    if (g_14185e458 && !g_1414237d0 && !g_1414237d8) {
        g_1414237d0 = g_14185e458(0xae9c2019);
        g_1414237d8 = 1;
    }
    if (!g_1414237d0)
        return 0xfffffffd;
    struct { Fn f; void *ctx; int r; } s;
    s.f = (Fn)g_1414237d0;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0xae9c2019, &s.ctx);
    s.r = s.f(a, b);
    g_14185e468 && g_14185e468(0xae9c2019, s.ctx, s.r);
    return s.r;
}
