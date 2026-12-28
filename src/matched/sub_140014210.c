extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141422ca8;
extern "C" unsigned char g_141422cb0;
typedef int (*Fn)(int, void *);
extern "C" int sub_140014210(int a, void *b)
{
    if (g_14185e458 && !g_141422ca8 && !g_141422cb0) {
        g_141422ca8 = g_14185e458(0x9abdd40d);
        g_141422cb0 = 1;
    }
    if (!g_141422ca8)
        return 0xfffffffd;
    struct { Fn f; void *ctx; int r; } s;
    s.f = (Fn)g_141422ca8;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0x9abdd40d, &s.ctx);
    s.r = s.f(a, b);
    g_14185e468 && g_14185e468(0x9abdd40d, s.ctx, s.r);
    return s.r;
}
