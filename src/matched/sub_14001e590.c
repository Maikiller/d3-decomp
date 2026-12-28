extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141423f08;
extern "C" unsigned char g_141423f10;
typedef int (*Fn)(int, void *);
extern "C" int sub_14001e590(int a, void *b)
{
    if (g_14185e458 && !g_141423f08 && !g_141423f10) {
        g_141423f08 = g_14185e458(0x8159e87a);
        g_141423f10 = 1;
    }
    if (!g_141423f08)
        return 0xfffffffd;
    struct { Fn f; void *ctx; int r; } s;
    s.f = (Fn)g_141423f08;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0x8159e87a, &s.ctx);
    s.r = s.f(a, b);
    g_14185e468 && g_14185e468(0x8159e87a, s.ctx, s.r);
    return s.r;
}
