extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141425000;
extern "C" unsigned char g_141425008;
typedef int (*Fn)(void *a, int b);
extern "C" int sub_140027b00(void *a, int b)
{
    if (g_14185e458 && !g_141425000 && !g_141425008) {
        g_141425000 = g_14185e458(0x68888eb4);
        g_141425008 = 1;
    }
    if (!g_141425000)
        return 0xfffffffd;
    struct { Fn f; void *ctx; int r; } s;
    s.f = (Fn)g_141425000;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0x68888eb4, &s.ctx);
    s.r = s.f(a, b);
    g_14185e468 && g_14185e468(0x68888eb4, s.ctx, s.r);
    return s.r;
}
