typedef int (*Callback)(void *, int, int, void *, void *);
extern Callback (*g_14185e458)(unsigned);
extern Callback g_1414257e0;
extern unsigned char g_1414257e8;
extern int (*g_14185e460)(unsigned, void **);
extern int (*g_14185e468)(unsigned, void *, int);
int sub_14002bf60(void *a, int b, int c, void *d, void *e) {
    if (g_14185e458 && !g_1414257e0 && !g_1414257e8) {
        g_1414257e0 = g_14185e458(0x473f7828);
        g_1414257e8 = 1;
    }
    struct { Callback fn; void *ctx; int result; } l;
    if (!g_1414257e0) return -3;
    l.fn = g_1414257e0;
    l.ctx = 0;
    g_14185e460 && g_14185e460(0x473f7828, &l.ctx);
    l.result = l.fn(a, b, c, d, e);
    g_14185e468 && g_14185e468(0x473f7828, l.ctx, l.result);
    return l.result;
}
