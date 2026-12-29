typedef int (*Proc)(void *, void *, void *, void *, void *, void *);
extern Proc (*g_14185e458)(unsigned);
extern int (*g_14185e460)(unsigned, void **);
extern int (*g_14185e468)(unsigned, void *, int);
extern Proc g_1414251c8;
extern unsigned char g_1414251d0;
int sub_140028a70(void *a, void *b, void *c, void *d, void *e, void *f) {
    if (g_14185e458 && !g_1414251c8 && !g_1414251d0) {
        g_1414251c8 = g_14185e458(0x5650beb);
        g_1414251d0 = 1;
    }
    if (!g_1414251c8) return -3;
    struct { Proc fn; void *context; int result; } call;
    call.fn = g_1414251c8;
    call.context = 0;
    g_14185e460 && g_14185e460(0x5650beb, &call.context);
    call.result = call.fn(a, b, c, d, e, f);
    g_14185e468 && g_14185e468(0x5650beb, call.context, call.result);
    return call.result;
}
