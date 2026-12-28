extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141424298;
extern "C" unsigned char g_1414242a0;
typedef int (*Fn)(void *, int, int, void *);
extern "C" int sub_140020510(void *a, int b, int c, void *d)
{
    if (g_14185e458 && !g_141424298 && !g_1414242a0) {
        g_141424298 = g_14185e458(0x4144111a);
        g_1414242a0 = 1;
    }
    if (!g_141424298)
        return 0xfffffffd;
    struct { Fn f; void *ctx; int r; } s;
    s.f = (Fn)g_141424298;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0x4144111a, &s.ctx);
    s.r = s.f(a, b, c, d);
    g_14185e468 && g_14185e468(0x4144111a, s.ctx, s.r);
    return s.r;
}
