extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141424598;
extern "C" unsigned char g_1414245a0;
typedef int (*Fn)(void *, void *, int, int, int);
extern "C" int sub_140021f30(void *a, void *b, int c, int d, int e)
{
    if (g_14185e458 && !g_141424598 && !g_1414245a0) {
        g_141424598 = g_14185e458(0x9b542831);
        g_1414245a0 = 1;
    }
    if (!g_141424598)
        return 0xfffffffd;
    struct { Fn f; void *ctx; int r; } s;
    s.f = (Fn)g_141424598;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0x9b542831, &s.ctx);
    s.r = s.f(a, b, c, d, e);
    g_14185e468 && g_14185e468(0x9b542831, s.ctx, s.r);
    return s.r;
}
