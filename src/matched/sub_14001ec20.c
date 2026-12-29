typedef int (*Callback)(void *, int, int, int);
extern Callback (*g_14185e458)(unsigned);
extern Callback g_141423fc8;
extern unsigned char g_141423fd0;
extern int (*g_14185e460)(unsigned, void **);
extern int (*g_14185e468)(unsigned, void *, int);
int sub_14001ec20(void *a, int b, int c, int d) {
    if (g_14185e458 && !g_141423fc8 && !g_141423fd0) {
        g_141423fc8 = g_14185e458(0x57d9060f);
        g_141423fd0 = 1;
    }
    struct { Callback fn; void *ctx; int result; } l;
    if (!g_141423fc8) return -3;
    l.fn = g_141423fc8;
    l.ctx = 0;
    g_14185e460 && g_14185e460(0x57d9060f, &l.ctx);
    l.result = l.fn(a, b, c, d);
    g_14185e468 && g_14185e468(0x57d9060f, l.ctx, l.result);
    return l.result;
}
