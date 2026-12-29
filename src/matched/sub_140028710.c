typedef int (*Callback)(void *a, unsigned char b, unsigned char c);
extern Callback (*g_14185e458)(unsigned);
extern int (*g_14185e460)(unsigned, void **);
extern int (*g_14185e468)(unsigned, void *, int);
extern Callback g_141425168;
extern unsigned char g_141425170;

int sub_140028710(void *a, unsigned char b, unsigned char c) {
    struct { Callback fn; void *ctx; int result; } state;
    if (g_14185e458 && !g_141425168 && !g_141425170) {
        g_141425168 = g_14185e458(0x1cf639d9);
        g_141425170 = 1;
    }
    if (!g_141425168) return 0xfffffffd;
    state.fn = g_141425168;
    state.ctx = 0;
    g_14185e460 && g_14185e460(0x1cf639d9, &state.ctx);
    state.result = state.fn(a,b,c);
    g_14185e468 && g_14185e468(0x1cf639d9, state.ctx, state.result);
    return state.result;
}
