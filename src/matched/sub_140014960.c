typedef int (*F)(void *, void *, void *);
extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141422d80;
extern "C" unsigned char g_141422d88;
extern "C" int sub_140014960(void *a, void *b, void *c)
{
    if (g_14185e458 && !g_141422d80 && !g_141422d88) {
        g_141422d80 = g_14185e458(0xaea3fa32);
        g_141422d88 = 1;
    }
    if (!g_141422d80)
        return 0xfffffffd;
    struct { F f; void *ctx; int r; } s;
    s.f = (F)g_141422d80;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0xaea3fa32, &s.ctx);
    s.r = s.f(a, b, c);
    g_14185e468 && g_14185e468(0xaea3fa32, s.ctx, s.r);
    return s.r;
}
