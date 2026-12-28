extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141424bb0;
extern "C" unsigned char g_141424bb8;
typedef int (*Fn)(void *a, int b);
extern "C" int sub_1400253c0(void *a, int b)
{
    if (g_14185e458 && !g_141424bb0 && !g_141424bb8) {
        g_141424bb0 = g_14185e458(0xf5dcfcba);
        g_141424bb8 = 1;
    }
    if (!g_141424bb0)
        return 0xfffffffd;
    struct { Fn f; void *ctx; int r; } s;
    s.f = (Fn)g_141424bb0;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0xf5dcfcba, &s.ctx);
    s.r = s.f(a, b);
    g_14185e468 && g_14185e468(0xf5dcfcba, s.ctx, s.r);
    return s.r;
}
