typedef int (*Callback)(int, int, void *);
extern Callback (*g_14185e458)(unsigned);
extern Callback g_141424898;
extern unsigned char g_1414248a0;
extern int (*g_14185e460)(unsigned, void **);
extern int (*g_14185e468)(unsigned, void *, int);
int sub_1400239e0(int a, int b, void *c) {
    if (g_14185e458 && !g_141424898 && !g_1414248a0) {
        g_141424898 = g_14185e458(0x24409f48);
        g_1414248a0 = 1;
    }
    struct { Callback fn; void *ctx; int result; } l;
    if (!g_141424898) return -3;
    l.fn = g_141424898;
    l.ctx = 0;
    g_14185e460 && g_14185e460(0x24409f48, &l.ctx);
    l.result = l.fn(a, b, c);
    g_14185e468 && g_14185e468(0x24409f48, l.ctx, l.result);
    return l.result;
}
