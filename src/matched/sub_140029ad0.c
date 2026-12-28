extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_1414253a8;
extern "C" unsigned char g_1414253b0;
typedef int (*Fn)(int, void *);
extern "C" int sub_140029ad0(int a, void *b)
{
    if (g_14185e458 && !g_1414253a8 && !g_1414253b0) {
        g_1414253a8 = g_14185e458(0x1e17e29b);
        g_1414253b0 = 1;
    }
    if (!g_1414253a8)
        return 0xfffffffd;
    struct { Fn f; void *ctx; int r; } s;
    s.f = (Fn)g_1414253a8;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0x1e17e29b, &s.ctx);
    s.r = s.f(a, b);
    g_14185e468 && g_14185e468(0x1e17e29b, s.ctx, s.r);
    return s.r;
}
