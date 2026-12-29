typedef int (*Fn)(int a, int b, int c);
extern Fn (*g_14185e458)(unsigned);
extern int (*g_14185e460)(unsigned, __int64 *);
extern int (*g_14185e468)(unsigned, __int64, int);
extern Fn g_141423260;
extern unsigned char g_141423268;

int sub_140017410(int a, int b, int c) {
    struct { Fn fn; __int64 cookie; int result; } state;
    if (g_14185e458 && !g_141423260 && !g_141423268) {
        g_141423260 = g_14185e458(0xfc31236c);
        g_141423268 = 1;
    }
    if (!g_141423260)
        return -3;
    state.fn = g_141423260;
    state.cookie = 0;
    g_14185e460 && g_14185e460(0xfc31236c, &state.cookie);
    state.result = state.fn(a, b, c);
    g_14185e468 && g_14185e468(0xfc31236c, state.cookie, state.result);
    return state.result;
}
