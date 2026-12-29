extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141424640;
extern "C" unsigned char g_141424648;
typedef int (*Fn)(int, int, int, void *, void *);
extern "C" int sub_140022500(int a, int b, int c, void *d, void *e)
{
    if (g_14185e458 && !g_141424640 && !g_141424648) {
        g_141424640 = g_14185e458(0xdc6dc8d3);
        g_141424648 = 1;
    }
    if (!g_141424640)
        return 0xfffffffd;
    struct { Fn f; void *ctx; int r; } s;
    s.f = (Fn)g_141424640;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0xdc6dc8d3, &s.ctx);
    s.r = s.f(a, b, c, d, e);
    g_14185e468 && g_14185e468(0xdc6dc8d3, s.ctx, s.r);
    return s.r;
}
