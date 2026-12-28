extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141422f00;
extern "C" unsigned char g_141422f08;
typedef int (*Fn)(void *, int, int, void *);
extern "C" int sub_140015660(void *a, int b, int c, void *d)
{
    if (g_14185e458 && !g_141422f00 && !g_141422f08) {
        g_141422f00 = g_14185e458(0x67efd887);
        g_141422f08 = 1;
    }
    if (!g_141422f00)
        return 0xfffffffd;
    struct { Fn f; void *ctx; int r; } s;
    s.f = (Fn)g_141422f00;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0x67efd887, &s.ctx);
    s.r = s.f(a, b, c, d);
    g_14185e468 && g_14185e468(0x67efd887, s.ctx, s.r);
    return s.r;
}
