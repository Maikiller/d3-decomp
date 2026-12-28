extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141423230;
extern "C" unsigned char g_141423238;
typedef int (*Fn)(int, void *);
extern "C" int sub_140017270(int a, void *b)
{
    if (g_14185e458 && !g_141423230 && !g_141423238) {
        g_141423230 = g_14185e458(0xc23df926);
        g_141423238 = 1;
    }
    if (!g_141423230)
        return 0xfffffffd;
    struct { Fn f; void *ctx; int r; } s;
    s.f = (Fn)g_141423230;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0xc23df926, &s.ctx);
    s.r = s.f(a, b);
    g_14185e468 && g_14185e468(0xc23df926, s.ctx, s.r);
    return s.r;
}
