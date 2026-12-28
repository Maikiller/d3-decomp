typedef int (*F)(void *, unsigned char);
extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141423e78;
extern "C" unsigned char g_141423e80;
extern "C" int sub_14001e090(void *a, unsigned char b)
{
    if (g_14185e458 && !g_141423e78 && !g_141423e80) {
        g_141423e78 = g_14185e458(0xfa579a0f);
        g_141423e80 = 1;
    }
    if (!g_141423e78)
        return 0xfffffffd;
    struct { F f; void *ctx; int r; } s;
    s.f = (F)g_141423e78;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0xfa579a0f, &s.ctx);
    s.r = s.f(a, b);
    g_14185e468 && g_14185e468(0xfa579a0f, s.ctx, s.r);
    return s.r;
}
