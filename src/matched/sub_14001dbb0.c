typedef int (*F)(void *, void *, int);
extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141423de8;
extern "C" unsigned char g_141423df0;
extern "C" int sub_14001dbb0(void *a, void *b, int c)
{
    if (g_14185e458 && !g_141423de8 && !g_141423df0) {
        g_141423de8 = g_14185e458(0x843c0256);
        g_141423df0 = 1;
    }
    if (!g_141423de8)
        return 0xfffffffd;
    struct { F f; void *ctx; int r; } s;
    s.f = (F)g_141423de8;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0x843c0256, &s.ctx);
    s.r = s.f(a, b, c);
    g_14185e468 && g_14185e468(0x843c0256, s.ctx, s.r);
    return s.r;
}
