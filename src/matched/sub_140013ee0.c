extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_141422c48;
extern "C" unsigned char g_141422c50;
typedef int (*Fn)(int, void *);
extern "C" int sub_140013ee0(int a, void *b)
{
    if (g_14185e458 && !g_141422c48 && !g_141422c50) {
        g_141422c48 = g_14185e458(0x6c2d048c);
        g_141422c50 = 1;
    }
    if (!g_141422c48)
        return 0xfffffffd;
    struct { Fn f; void *ctx; int r; } s;
    s.f = (Fn)g_141422c48;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0x6c2d048c, &s.ctx);
    s.r = s.f(a, b);
    g_14185e468 && g_14185e468(0x6c2d048c, s.ctx, s.r);
    return s.r;
}
