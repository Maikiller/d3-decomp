typedef int (*Callback)(void *, int, int, void *, void *);
extern Callback (*g_14185e458)(unsigned);
extern Callback g_141423758;
extern unsigned char g_141423760;
extern int (*g_14185e460)(unsigned, void **);
extern int (*g_14185e468)(unsigned, void *, int);
int sub_14001a060(void *a, int b, int c, void *d, void *e) {
    if (g_14185e458 && !g_141423758 && !g_141423760) {
        g_141423758 = g_14185e458(0x55255d05);
        g_141423760 = 1;
    }
    struct { Callback fn; void *ctx; int result; } l;
    if (!g_141423758) return -3;
    l.fn = g_141423758;
    l.ctx = 0;
    g_14185e460 && g_14185e460(0x55255d05, &l.ctx);
    l.result = l.fn(a, b, c, d, e);
    g_14185e468 && g_14185e468(0x55255d05, l.ctx, l.result);
    return l.result;
}
