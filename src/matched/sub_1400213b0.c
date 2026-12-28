extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141424448;
extern "C" unsigned char g_141424450;
typedef int (*Fn)(int a, void *b, void *c);
extern "C" int sub_1400213b0(int a, void *b, void *c)
{
    if (g_14185e458 && !g_141424448 && !g_141424450) {
        g_141424448 = g_14185e458(0xcadcb956);
        g_141424450 = 1;
    }
    if (!g_141424448)
        return 0xfffffffd;
    struct { Fn f; void *ctx; int r; } s;
    s.f = (Fn)g_141424448;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0xcadcb956, &s.ctx);
    s.r = s.f(a, b, c);
    g_14185e468 && g_14185e468(0xcadcb956, s.ctx, s.r);
    return s.r;
}
