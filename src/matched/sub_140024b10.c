extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141424aa8;
extern "C" unsigned char g_141424ab0;
typedef int (*Fn)(void *a, int b);
extern "C" int sub_140024b10(void *a, int b)
{
    if (g_14185e458 && !g_141424aa8 && !g_141424ab0) {
        g_141424aa8 = g_14185e458(0x932cb140);
        g_141424ab0 = 1;
    }
    if (!g_141424aa8)
        return 0xfffffffd;
    struct { Fn f; void *ctx; int r; } s;
    s.f = (Fn)g_141424aa8;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0x932cb140, &s.ctx);
    s.r = s.f(a, b);
    g_14185e468 && g_14185e468(0x932cb140, s.ctx, s.r);
    return s.r;
}
