extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_1414246d0;
extern "C" unsigned char g_1414246d8;
typedef int (*Fn)(void *, int, int, void *);
extern "C" int sub_140022a60(void *a, int b, int c, void *d)
{
    if (g_14185e458 && !g_1414246d0 && !g_1414246d8) {
        g_1414246d0 = g_14185e458(0xb033b140);
        g_1414246d8 = 1;
    }
    if (!g_1414246d0)
        return 0xfffffffd;
    struct { Fn f; void *ctx; int r; } s;
    s.f = (Fn)g_1414246d0;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0xb033b140, &s.ctx);
    s.r = s.f(a, b, c, d);
    g_14185e468 && g_14185e468(0xb033b140, s.ctx, s.r);
    return s.r;
}
