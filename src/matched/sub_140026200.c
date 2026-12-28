typedef int (*F)(void *, int, void *, void *, void *, int);
extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141424d18;
extern "C" unsigned char g_141424d20;
extern "C" int sub_140026200(void *a, int b, void *c, void *d, void *e, int f)
{
    if (g_14185e458 && !g_141424d18 && !g_141424d20) {
        g_141424d18 = g_14185e458(0xecd8f8cf);
        g_141424d20 = 1;
    }
    if (!g_141424d18)
        return 0xfffffffd;
    struct { F f; void *ctx; int r; } s;
    s.f = (F)g_141424d18;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0xecd8f8cf, &s.ctx);
    s.r = s.f(a, b, c, d, e, f);
    g_14185e468 && g_14185e468(0xecd8f8cf, s.ctx, s.r);
    return s.r;
}
