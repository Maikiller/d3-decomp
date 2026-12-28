extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141424208;
extern "C" unsigned char g_141424210;
typedef int (*Fn)(void *, int, int, void *);
extern "C" int sub_140020010(void *a, int b, int c, void *d)
{
    if (g_14185e458 && !g_141424208 && !g_141424210) {
        g_141424208 = g_14185e458(0x42892957);
        g_141424210 = 1;
    }
    if (!g_141424208)
        return 0xfffffffd;
    struct { Fn f; void *ctx; int r; } s;
    s.f = (Fn)g_141424208;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0x42892957, &s.ctx);
    s.r = s.f(a, b, c, d);
    g_14185e468 && g_14185e468(0x42892957, s.ctx, s.r);
    return s.r;
}
