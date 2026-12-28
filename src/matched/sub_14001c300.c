extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141423b18;
extern "C" unsigned char g_141423b20;
typedef int (*Fn)(void *a, int b);
extern "C" int sub_14001c300(void *a, int b)
{
    if (g_14185e458 && !g_141423b18 && !g_141423b20) {
        g_141423b18 = g_14185e458(0x34c9c2d4);
        g_141423b20 = 1;
    }
    if (!g_141423b18)
        return 0xfffffffd;
    struct { Fn f; void *ctx; int r; } s;
    s.f = (Fn)g_141423b18;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0x34c9c2d4, &s.ctx);
    s.r = s.f(a, b);
    g_14185e468 && g_14185e468(0x34c9c2d4, s.ctx, s.r);
    return s.r;
}
