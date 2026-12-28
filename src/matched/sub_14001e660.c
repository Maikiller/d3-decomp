extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141423f20;
extern "C" unsigned char g_141423f28;
typedef int (*Fn)(int, void *);
extern "C" int sub_14001e660(int a, void *b)
{
    if (g_14185e458 && !g_141423f20 && !g_141423f28) {
        g_141423f20 = g_14185e458(0xfcabd23a);
        g_141423f28 = 1;
    }
    if (!g_141423f20)
        return 0xfffffffd;
    struct { Fn f; void *ctx; int r; } s;
    s.f = (Fn)g_141423f20;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0xfcabd23a, &s.ctx);
    s.r = s.f(a, b);
    g_14185e468 && g_14185e468(0xfcabd23a, s.ctx, s.r);
    return s.r;
}
