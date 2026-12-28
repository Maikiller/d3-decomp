typedef int (*F)(void *, unsigned char);
extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141424b98;
extern "C" unsigned char g_141424ba0;
extern "C" int sub_1400252f0(void *a, unsigned char b)
{
    if (g_14185e458 && !g_141424b98 && !g_141424ba0) {
        g_141424b98 = g_14185e458(0x315e0ef0);
        g_141424ba0 = 1;
    }
    if (!g_141424b98)
        return 0xfffffffd;
    struct { F f; void *ctx; int r; } s;
    s.f = (F)g_141424b98;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0x315e0ef0, &s.ctx);
    s.r = s.f(a, b);
    g_14185e468 && g_14185e468(0x315e0ef0, s.ctx, s.r);
    return s.r;
}
