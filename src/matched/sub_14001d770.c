typedef int (*F)(void *, void *, int);
extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141423d70;
extern "C" unsigned char g_141423d78;
extern "C" int sub_14001d770(void *a, void *b, int c)
{
    if (g_14185e458 && !g_141423d70 && !g_141423d78) {
        g_141423d70 = g_14185e458(0x8f6ed0fb);
        g_141423d78 = 1;
    }
    if (!g_141423d70)
        return 0xfffffffd;
    struct { F f; void *ctx; int r; } s;
    s.f = (F)g_141423d70;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0x8f6ed0fb, &s.ctx);
    s.r = s.f(a, b, c);
    g_14185e468 && g_14185e468(0x8f6ed0fb, s.ctx, s.r);
    return s.r;
}
