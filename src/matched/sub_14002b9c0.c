extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141425738;
extern "C" unsigned char g_141425740;
typedef int (*Fn)(int a, void *b, void *c);
extern "C" int sub_14002b9c0(int a, void *b, void *c)
{
    if (g_14185e458 && !g_141425738 && !g_141425740) {
        g_141425738 = g_14185e458(0xa57457a4);
        g_141425740 = 1;
    }
    if (!g_141425738)
        return 0xfffffffd;
    struct { Fn f; void *ctx; int r; } s;
    s.f = (Fn)g_141425738;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0xa57457a4, &s.ctx);
    s.r = s.f(a, b, c);
    g_14185e468 && g_14185e468(0xa57457a4, s.ctx, s.r);
    return s.r;
}
