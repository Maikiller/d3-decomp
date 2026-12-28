typedef int (*F)(void *, int, void *, void *, void *, int);
extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141424cd0;
extern "C" unsigned char g_141424cd8;
extern "C" int sub_140025f00(void *a, int b, void *c, void *d, void *e, int f)
{
    if (g_14185e458 && !g_141424cd0 && !g_141424cd8) {
        g_141424cd0 = g_14185e458(0x912ac28f);
        g_141424cd8 = 1;
    }
    if (!g_141424cd0)
        return 0xfffffffd;
    struct { F f; void *ctx; int r; } s;
    s.f = (F)g_141424cd0;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0x912ac28f, &s.ctx);
    s.r = s.f(a, b, c, d, e, f);
    g_14185e468 && g_14185e468(0x912ac28f, s.ctx, s.r);
    return s.r;
}
