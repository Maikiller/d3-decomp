extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_1414232c0;
extern "C" unsigned char g_1414232c8;
typedef int (*Fn)(int, unsigned char);
extern "C" int sub_140017750(int a, unsigned char b)
{
    if (g_14185e458 && !g_1414232c0 && !g_1414232c8) {
        g_1414232c0 = g_14185e458(0xe99ba7f3);
        g_1414232c8 = 1;
    }
    if (!g_1414232c0)
        return 0xfffffffd;
    struct { Fn f; void *ctx; int r; } s;
    s.f = (Fn)g_1414232c0;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0xe99ba7f3, &s.ctx);
    s.r = s.f(a, b);
    g_14185e468 && g_14185e468(0xe99ba7f3, s.ctx, s.r);
    return s.r;
}
