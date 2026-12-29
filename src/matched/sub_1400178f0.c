extern __int64 (*g_14185e458)(unsigned);
extern int (*g_14185e460)(unsigned, void **);
extern int (*g_14185e468)(unsigned, void *, int);
extern __int64 g_1414232f0;
extern unsigned char g_1414232f8;
struct Call { int (*fn)(int, unsigned); void *ctx; int result; };
int sub_1400178f0(int a, unsigned b) {
    if (g_14185e458 && !g_1414232f0 && !g_1414232f8) {
        g_1414232f0 = g_14185e458(0x13199b3d);
        g_1414232f8 = 1;
    }
    if (!g_1414232f0) return -3;
    {
        struct Call c;
        c.fn = (int (*)(int, unsigned))g_1414232f0;
        c.ctx = 0;
        if (g_14185e460 && g_14185e460(0x13199b3d, &c.ctx));
        c.result = c.fn(a, b);
        if (g_14185e468 && g_14185e468(0x13199b3d, c.ctx, c.result));
        return c.result;
    }
}
