typedef int (*F)(void *, void *, void *);
extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141422d08;
extern "C" unsigned char g_141422d10;
extern "C" int sub_140014550(void *a, void *b, void *c)
{
    if (g_14185e458 && !g_141422d08 && !g_141422d10) {
        g_141422d08 = g_14185e458(0x34ef9506);
        g_141422d10 = 1;
    }
    if (!g_141422d08)
        return 0xfffffffd;
    struct { F f; void *ctx; int r; } s;
    s.f = (F)g_141422d08;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0x34ef9506, &s.ctx);
    s.r = s.f(a, b, c);
    g_14185e468 && g_14185e468(0x34ef9506, s.ctx, s.r);
    return s.r;
}
