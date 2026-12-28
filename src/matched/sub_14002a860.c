typedef int (*F)(void *, void *, void *);
extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141425540;
extern "C" unsigned char g_141425548;
extern "C" int sub_14002a860(void *a, void *b, void *c)
{
    if (g_14185e458 && !g_141425540 && !g_141425548) {
        g_141425540 = g_14185e458(0xc5ea85a1);
        g_141425548 = 1;
    }
    if (!g_141425540)
        return 0xfffffffd;
    struct { F f; void *ctx; int r; } s;
    s.f = (F)g_141425540;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0xc5ea85a1, &s.ctx);
    s.r = s.f(a, b, c);
    g_14185e468 && g_14185e468(0xc5ea85a1, s.ctx, s.r);
    return s.r;
}
