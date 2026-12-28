extern "C" void *(*g_14185e458)(unsigned);
extern "C" int (*g_14185e460)(unsigned, void **);
extern "C" int (*g_14185e468)(unsigned, void *, int);
extern "C" void *g_1414244f0;
extern "C" unsigned char g_1414244f8;
typedef int (*Fn)(void *a, int b);
extern "C" int sub_140021950(void *a, int b)
{
    if (g_14185e458 && !g_1414244f0 && !g_1414244f8) {
        g_1414244f0 = g_14185e458(0x8354a8f4);
        g_1414244f8 = 1;
    }
    if (!g_1414244f0)
        return 0xfffffffd;
    struct { Fn f; void *ctx; int r; } s;
    s.f = (Fn)g_1414244f0;
    s.ctx = 0;
    g_14185e460 && g_14185e460(0x8354a8f4, &s.ctx);
    s.r = s.f(a, b);
    g_14185e468 && g_14185e468(0x8354a8f4, s.ctx, s.r);
    return s.r;
}
