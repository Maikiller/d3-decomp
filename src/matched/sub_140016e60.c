extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_1414231b8;
extern "C" unsigned char g_1414231c0;
typedef int (*Fn)(void *a, int b);
extern "C" int sub_140016e60(void *a, int b)
{
    if (g_14185e458 && !g_1414231b8 && !g_1414231c0) {
        g_1414231b8 = g_14185e458(0xd44d3c4e);
        g_1414231c0 = 1;
    }
    if (!g_1414231b8)
        return 0xfffffffd;
    struct { Fn f; void *ctx; int r; } s;
    s.f = (Fn)g_1414231b8;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0xd44d3c4e, &s.ctx);
    s.r = s.f(a, b);
    g_14185e468 && g_14185e468(0xd44d3c4e, s.ctx, s.r);
    return s.r;
}
