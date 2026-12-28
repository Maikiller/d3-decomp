extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141424d48;
extern "C" unsigned char g_141424d50;
typedef int (*Fn)(int a, void *b, void *c);
extern "C" int sub_1400263c0(int a, void *b, void *c)
{
    if (g_14185e458 && !g_141424d48 && !g_141424d50) {
        g_141424d48 = g_14185e458(0x624e21c2);
        g_141424d50 = 1;
    }
    if (!g_141424d48)
        return 0xfffffffd;
    struct { Fn f; void *ctx; int r; } s;
    s.f = (Fn)g_141424d48;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0x624e21c2, &s.ctx);
    s.r = s.f(a, b, c);
    g_14185e468 && g_14185e468(0x624e21c2, s.ctx, s.r);
    return s.r;
}
