extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141423848;
extern "C" unsigned char g_141423850;
typedef int (*Fn)(void *, int, float, float);
extern "C" int sub_14001a8b0(void *a, int b, float c, float d)
{
    if (g_14185e458 && !g_141423848 && !g_141423850) {
        g_141423848 = g_14185e458(0x4eadf5d2);
        g_141423850 = 1;
    }
    if (!g_141423848)
        return 0xfffffffd;
    struct { Fn f; void *ctx; int r; } s;
    s.f = (Fn)g_141423848;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0x4eadf5d2, &s.ctx);
    s.r = s.f(a, b, c, d);
    g_14185e468 && g_14185e468(0x4eadf5d2, s.ctx, s.r);
    return s.r;
}
