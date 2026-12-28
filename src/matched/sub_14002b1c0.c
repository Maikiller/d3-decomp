extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141425648;
extern "C" unsigned char g_141425650;
typedef int (*Fn)(int, void *);
extern "C" int sub_14002b1c0(int a, void *b)
{
    if (g_14185e458 && !g_141425648 && !g_141425650) {
        g_141425648 = g_14185e458(0xd61cbe6e);
        g_141425650 = 1;
    }
    if (!g_141425648)
        return 0xfffffffd;
    struct { Fn f; void *ctx; int r; } s;
    s.f = (Fn)g_141425648;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0xd61cbe6e, &s.ctx);
    s.r = s.f(a, b);
    g_14185e468 && g_14185e468(0xd61cbe6e, s.ctx, s.r);
    return s.r;
}
