typedef int (*Callback)(int a, float b);
extern Callback (*g_14185e458)(unsigned);
extern int (*g_14185e460)(unsigned, void **);
extern int (*g_14185e468)(unsigned, void *, int);
extern Callback g_1414232a8;
extern unsigned char g_1414232b0;

int sub_140017680(int a, float b) {
    struct { Callback fn; void *ctx; int result; } state;
    if (g_14185e458 && !g_1414232a8 && !g_1414232b0) {
        g_1414232a8 = g_14185e458(0x157e45c4);
        g_1414232b0 = 1;
    }
    if (!g_1414232a8) return 0xfffffffd;
    state.fn = g_1414232a8;
    state.ctx = 0;
    g_14185e460 && g_14185e460(0x157e45c4, &state.ctx);
    state.result = state.fn(a,b);
    g_14185e468 && g_14185e468(0x157e45c4, state.ctx, state.result);
    return state.result;
}
