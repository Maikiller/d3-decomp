typedef int (*Callback)(void *a, unsigned char b, unsigned char c);
extern Callback (*g_14185e458)(unsigned);
extern int (*g_14185e460)(unsigned, void **);
extern int (*g_14185e468)(unsigned, void *, int);
extern Callback g_141425138;
extern unsigned char g_141425140;

int sub_140028570(void *a, unsigned char b, unsigned char c) {
    struct { Callback fn; void *ctx; int result; } state;
    if (g_14185e458 && !g_141425138 && !g_141425140) {
        g_141425138 = g_14185e458(0xc02eec20);
        g_141425140 = 1;
    }
    if (!g_141425138) return 0xfffffffd;
    state.fn = g_141425138;
    state.ctx = 0;
    g_14185e460 && g_14185e460(0xc02eec20, &state.ctx);
    state.result = state.fn(a,b,c);
    g_14185e468 && g_14185e468(0xc02eec20, state.ctx, state.result);
    return state.result;
}
