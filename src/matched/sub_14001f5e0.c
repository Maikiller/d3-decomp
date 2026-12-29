typedef int (*Callback)(void *, int, int, int);
extern Callback (*g_14185e458)(unsigned);
extern Callback g_1414240e8;
extern unsigned char g_1414240f0;
extern int (*g_14185e460)(unsigned, void **);
extern int (*g_14185e468)(unsigned, void *, int);
int sub_14001f5e0(void *a, int b, int c, int d) {
    if (g_14185e458 && !g_1414240e8 && !g_1414240f0) {
        g_1414240e8 = g_14185e458(0x50016c78);
        g_1414240f0 = 1;
    }
    struct { Callback fn; void *ctx; int result; } l;
    if (!g_1414240e8) return -3;
    l.fn = g_1414240e8;
    l.ctx = 0;
    g_14185e460 && g_14185e460(0x50016c78, &l.ctx);
    l.result = l.fn(a, b, c, d);
    g_14185e468 && g_14185e468(0x50016c78, l.ctx, l.result);
    return l.result;
}
