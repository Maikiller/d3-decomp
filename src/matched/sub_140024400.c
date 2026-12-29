typedef int (*Fn)(void *p, float x);
extern Fn (*g_14185e458)(unsigned);
extern int (*g_14185e460)(unsigned, __int64 *);
extern int (*g_14185e468)(unsigned, __int64, int);
extern Fn g_1414249d0;
extern unsigned char g_1414249d8;

int sub_140024400(void *p, float x) {
    struct { Fn fn; __int64 cookie; int result; } state;
    if (g_14185e458 && !g_1414249d0 && !g_1414249d8) {
        g_1414249d0 = g_14185e458(0x5c069fa3);
        g_1414249d8 = 1;
    }
    if (!g_1414249d0)
        return -3;
    state.fn = g_1414249d0;
    state.cookie = 0;
    g_14185e460 && g_14185e460(0x5c069fa3, &state.cookie);
    state.result = state.fn(p, x);
    g_14185e468 && g_14185e468(0x5c069fa3, state.cookie, state.result);
    return state.result;
}
