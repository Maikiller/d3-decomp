extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141425378;
extern "C" unsigned char g_141425380;
typedef int (*Fn)(int, void *);
extern "C" int sub_140029930(int a, void *b)
{
    if (g_14185e458 && !g_141425378 && !g_141425380) {
        g_141425378 = g_14185e458(0x63685979);
        g_141425380 = 1;
    }
    if (!g_141425378)
        return 0xfffffffd;
    struct { Fn f; void *ctx; int r; } s;
    s.f = (Fn)g_141425378;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0x63685979, &s.ctx);
    s.r = s.f(a, b);
    g_14185e468 && g_14185e468(0x63685979, s.ctx, s.r);
    return s.r;
}
