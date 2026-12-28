typedef int (*F)(void *, unsigned char);
extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141424ad8;
extern "C" unsigned char g_141424ae0;
extern "C" int sub_140024ca0(void *a, unsigned char b)
{
    if (g_14185e458 && !g_141424ad8 && !g_141424ae0) {
        g_141424ad8 = g_14185e458(0x3cd58f89);
        g_141424ae0 = 1;
    }
    if (!g_141424ad8)
        return 0xfffffffd;
    struct { F f; void *ctx; int r; } s;
    s.f = (F)g_141424ad8;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0x3cd58f89, &s.ctx);
    s.r = s.f(a, b);
    g_14185e468 && g_14185e468(0x3cd58f89, s.ctx, s.r);
    return s.r;
}
