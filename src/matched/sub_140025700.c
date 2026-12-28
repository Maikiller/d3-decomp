typedef int (*F)(void *, int, void *, void *, void *, int);
extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141424c10;
extern "C" unsigned char g_141424c18;
extern "C" int sub_140025700(void *a, int b, void *c, void *d, void *e, int f)
{
    if (g_14185e458 && !g_141424c10 && !g_141424c18) {
        g_141424c10 = g_14185e458(0x416c07b3);
        g_141424c18 = 1;
    }
    if (!g_141424c10)
        return 0xfffffffd;
    struct { F f; void *ctx; int r; } s;
    s.f = (F)g_141424c10;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0x416c07b3, &s.ctx);
    s.r = s.f(a, b, c, d, e, f);
    g_14185e468 && g_14185e468(0x416c07b3, s.ctx, s.r);
    return s.r;
}
