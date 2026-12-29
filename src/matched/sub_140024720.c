typedef int (*Fn)(void *p, float x);
extern Fn (*g_14185e458)(unsigned);
extern int (*g_14185e460)(unsigned, __int64 *);
extern int (*g_14185e468)(unsigned, __int64, int);
extern Fn g_141424a30;
extern unsigned char g_141424a38;

int sub_140024720(void *p, float x) {
    struct { Fn fn; __int64 cookie; int result; } state;
    if (g_14185e458 && !g_141424a30 && !g_141424a38) {
        g_141424a30 = g_14185e458(0x3dd6b54b);
        g_141424a38 = 1;
    }
    if (!g_141424a30)
        return -3;
    state.fn = g_141424a30;
    state.cookie = 0;
    g_14185e460 && g_14185e460(0x3dd6b54b, &state.cookie);
    state.result = state.fn(p, x);
    g_14185e468 && g_14185e468(0x3dd6b54b, state.cookie, state.result);
    return state.result;
}
