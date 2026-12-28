typedef int (*F)(void *, void *, void *);
extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141424388;
extern "C" unsigned char g_141424390;
extern "C" int sub_140020d70(void *a, void *b, void *c)
{
    if (g_14185e458 && !g_141424388 && !g_141424390) {
        g_141424388 = g_14185e458(0x66fb7fc0);
        g_141424390 = 1;
    }
    if (!g_141424388)
        return 0xfffffffd;
    struct { F f; void *ctx; int r; } s;
    s.f = (F)g_141424388;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0x66fb7fc0, &s.ctx);
    s.r = s.f(a, b, c);
    g_14185e468 && g_14185e468(0x66fb7fc0, s.ctx, s.r);
    return s.r;
}
