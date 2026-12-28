typedef int (*F)(void *, void *, int);
extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141425660;
extern "C" unsigned char g_141425668;
extern "C" int sub_14002b290(void *a, void *b, int c)
{
    if (g_14185e458 && !g_141425660 && !g_141425668) {
        g_141425660 = g_14185e458(0xe4a26362);
        g_141425668 = 1;
    }
    if (!g_141425660)
        return 0xfffffffd;
    struct { F f; void *ctx; int r; } s;
    s.f = (F)g_141425660;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0xe4a26362, &s.ctx);
    s.r = s.f(a, b, c);
    g_14185e468 && g_14185e468(0xe4a26362, s.ctx, s.r);
    return s.r;
}
