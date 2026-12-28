extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141424d90;
extern "C" unsigned char g_141424d98;
typedef int (*Fn)(void *a, int b);
extern "C" int sub_140026630(void *a, int b)
{
    if (g_14185e458 && !g_141424d90 && !g_141424d98) {
        g_141424d90 = g_14185e458(0xd01bd237);
        g_141424d98 = 1;
    }
    if (!g_141424d90)
        return 0xfffffffd;
    struct { Fn f; void *ctx; int r; } s;
    s.f = (Fn)g_141424d90;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0xd01bd237, &s.ctx);
    s.r = s.f(a, b);
    g_14185e468 && g_14185e468(0xd01bd237, s.ctx, s.r);
    return s.r;
}
