extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141422f60;
extern "C" unsigned char g_141422f68;
typedef int (*Fn)(int, void *);
extern "C" int sub_1400159c0(int a, void *b)
{
    if (g_14185e458 && !g_141422f60 && !g_141422f68) {
        g_141422f60 = g_14185e458(0x3230d69a);
        g_141422f68 = 1;
    }
    if (!g_141422f60)
        return 0xfffffffd;
    struct { Fn f; void *ctx; int r; } s;
    s.f = (Fn)g_141422f60;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0x3230d69a, &s.ctx);
    s.r = s.f(a, b);
    g_14185e468 && g_14185e468(0x3230d69a, s.ctx, s.r);
    return s.r;
}
