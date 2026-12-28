typedef int (*F)(void *, void *, void *);
extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141424af0;
extern "C" unsigned char g_141424af8;
extern "C" int sub_140024d70(void *a, void *b, void *c)
{
    if (g_14185e458 && !g_141424af0 && !g_141424af8) {
        g_141424af0 = g_14185e458(0x6b9b409e);
        g_141424af8 = 1;
    }
    if (!g_141424af0)
        return 0xfffffffd;
    struct { F f; void *ctx; int r; } s;
    s.f = (F)g_141424af0;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0x6b9b409e, &s.ctx);
    s.r = s.f(a, b, c);
    g_14185e468 && g_14185e468(0x6b9b409e, s.ctx, s.r);
    return s.r;
}
