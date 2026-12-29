typedef int (*Callback)(int a, float b);
extern Callback (*g_14185e458)(unsigned);
extern int (*g_14185e460)(unsigned, void **);
extern int (*g_14185e468)(unsigned, void *, int);
extern Callback g_141423290;
extern unsigned char g_141423298;

int sub_1400175b0(int a, float b) {
    struct { Callback fn; void *ctx; int result; } state;
    if (g_14185e458 && !g_141423290 && !g_141423298) {
        g_141423290 = g_14185e458(0xfcb16330);
        g_141423298 = 1;
    }
    if (!g_141423290) return 0xfffffffd;
    state.fn = g_141423290;
    state.ctx = 0;
    g_14185e460 && g_14185e460(0xfcb16330, &state.ctx);
    state.result = state.fn(a,b);
    g_14185e468 && g_14185e468(0xfcb16330, state.ctx, state.result);
    return state.result;
}
