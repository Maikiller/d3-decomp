extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_1414232d8;
extern "C" unsigned char g_1414232e0;
typedef int (*Fn)(int, unsigned char);
extern "C" int sub_140017820(int a, unsigned char b)
{
    if (g_14185e458 && !g_1414232d8 && !g_1414232e0) {
        g_1414232d8 = g_14185e458(0x3e2804a2);
        g_1414232e0 = 1;
    }
    if (!g_1414232d8)
        return 0xfffffffd;
    struct { Fn f; void *ctx; int r; } s;
    s.f = (Fn)g_1414232d8;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0x3e2804a2, &s.ctx);
    s.r = s.f(a, b);
    g_14185e468 && g_14185e468(0x3e2804a2, s.ctx, s.r);
    return s.r;
}
