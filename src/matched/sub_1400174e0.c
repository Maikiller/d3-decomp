typedef int (*Callback)(int, int, void *);
extern Callback (*g_14185e458)(unsigned);
extern Callback g_141423278;
extern unsigned char g_141423280;
extern int (*g_14185e460)(unsigned, void **);
extern int (*g_14185e468)(unsigned, void *, int);
int sub_1400174e0(int a, int b, void *c) {
    if (g_14185e458 && !g_141423278 && !g_141423280) {
        g_141423278 = g_14185e458(0xd2f6c499);
        g_141423280 = 1;
    }
    struct { Callback fn; void *ctx; int result; } l;
    if (!g_141423278) return -3;
    l.fn = g_141423278;
    l.ctx = 0;
    g_14185e460 && g_14185e460(0xd2f6c499, &l.ctx);
    l.result = l.fn(a, b, c);
    g_14185e468 && g_14185e468(0xd2f6c499, l.ctx, l.result);
    return l.result;
}
