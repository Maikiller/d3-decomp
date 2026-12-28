extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141422f48;
extern "C" unsigned char g_141422f50;
typedef int (*Fn)(int, void *);
extern "C" int sub_1400158f0(int a, void *b)
{
    if (g_14185e458 && !g_141422f48 && !g_141422f50) {
        g_141422f48 = g_14185e458(0x92f9d80d);
        g_141422f50 = 1;
    }
    if (!g_141422f48)
        return 0xfffffffd;
    struct { Fn f; void *ctx; int r; } s;
    s.f = (Fn)g_141422f48;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0x92f9d80d, &s.ctx);
    s.r = s.f(a, b);
    g_14185e468 && g_14185e468(0x92f9d80d, s.ctx, s.r);
    return s.r;
}
