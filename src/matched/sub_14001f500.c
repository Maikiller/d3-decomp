extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_1414240d0;
extern "C" unsigned char g_1414240d8;
typedef int (*Fn)(void *, int, int, void *);
extern "C" int sub_14001f500(void *a, int b, int c, void *d)
{
    if (g_14185e458 && !g_1414240d0 && !g_1414240d8) {
        g_1414240d0 = g_14185e458(0x76bfa16b);
        g_1414240d8 = 1;
    }
    if (!g_1414240d0)
        return 0xfffffffd;
    struct { Fn f; void *ctx; int r; } s;
    s.f = (Fn)g_1414240d0;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0x76bfa16b, &s.ctx);
    s.r = s.f(a, b, c, d);
    g_14185e468 && g_14185e468(0x76bfa16b, s.ctx, s.r);
    return s.r;
}
