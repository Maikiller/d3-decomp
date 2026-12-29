extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141423788;
extern "C" unsigned char g_141423790;
typedef int (*Fn)(void *, void *, int, int, int);
extern "C" int sub_14001a220(void *a, void *b, int c, int d, int e)
{
    if (g_14185e458 && !g_141423788 && !g_141423790) {
        g_141423788 = g_14185e458(0xab7c2dc);
        g_141423790 = 1;
    }
    if (!g_141423788)
        return 0xfffffffd;
    struct { Fn f; void *ctx; int r; } s;
    s.f = (Fn)g_141423788;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0xab7c2dc, &s.ctx);
    s.r = s.f(a, b, c, d, e);
    g_14185e468 && g_14185e468(0xab7c2dc, s.ctx, s.r);
    return s.r;
}
