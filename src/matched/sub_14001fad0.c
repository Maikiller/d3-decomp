typedef int (*Fn)(int a, int b, int c);
extern Fn (*g_14185e458)(unsigned);
extern int (*g_14185e460)(unsigned, __int64 *);
extern int (*g_14185e468)(unsigned, __int64, int);
extern Fn g_141424178;
extern unsigned char g_141424180;

int sub_14001fad0(int a, int b, int c) {
    struct { Fn fn; __int64 cookie; int result; } state;
    if (g_14185e458 && !g_141424178 && !g_141424180) {
        g_141424178 = g_14185e458(0xb47a657e);
        g_141424180 = 1;
    }
    if (!g_141424178)
        return -3;
    state.fn = g_141424178;
    state.cookie = 0;
    g_14185e460 && g_14185e460(0xb47a657e, &state.cookie);
    state.result = state.fn(a, b, c);
    g_14185e468 && g_14185e468(0xb47a657e, state.cookie, state.result);
    return state.result;
}
