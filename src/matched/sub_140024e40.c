extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141424b08;
extern "C" unsigned char g_141424b10;
typedef int (*Fn)(void *a, int b);
extern "C" int sub_140024e40(void *a, int b)
{
    if (g_14185e458 && !g_141424b08 && !g_141424b10) {
        g_141424b08 = g_14185e458(0x96eea9f8);
        g_141424b10 = 1;
    }
    if (!g_141424b08)
        return 0xfffffffd;
    struct { Fn f; void *ctx; int r; } s;
    s.f = (Fn)g_141424b08;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0x96eea9f8, &s.ctx);
    s.r = s.f(a, b);
    g_14185e468 && g_14185e468(0x96eea9f8, s.ctx, s.r);
    return s.r;
}
