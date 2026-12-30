extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_1414230e0;
extern "C" unsigned char g_1414230e8;
typedef int (*Fn)(void *, void *, void *, void *, void *, int);
extern "C" int sub_1400166c0(void *a, void *b, void *c, void *d, void *e, int f)
{
    if (g_14185e458 && !g_1414230e0 && !g_1414230e8) {
        g_1414230e0 = g_14185e458(0x22de03aa);
        g_1414230e8 = 1;
    }
    if (!g_1414230e0)
        return 0xfffffffd;
    struct { Fn f; void *ctx; int r; } s;
    s.f = (Fn)g_1414230e0;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0x22de03aa, &s.ctx);
    s.r = s.f(a, b, c, d, e, f);
    g_14185e468 && g_14185e468(0x22de03aa, s.ctx, s.r);
    return s.r;
}
