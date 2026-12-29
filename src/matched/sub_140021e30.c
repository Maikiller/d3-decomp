typedef int (*Proc)(void *, void *, void *, void *, void *, void *);
extern Proc (*g_14185e458)(unsigned);
extern int (*g_14185e460)(unsigned, void **);
extern int (*g_14185e468)(unsigned, void *, int);
extern Proc g_141424580;
extern unsigned char g_141424588;
int sub_140021e30(void *a, void *b, void *c, void *d, void *e, void *f) {
    if (g_14185e458 && !g_141424580 && !g_141424588) {
        g_141424580 = g_14185e458(0x989685f0);
        g_141424588 = 1;
    }
    if (!g_141424580) return -3;
    struct { Proc fn; void *context; int result; } call;
    call.fn = g_141424580;
    call.context = 0;
    g_14185e460 && g_14185e460(0x989685f0, &call.context);
    call.result = call.fn(a, b, c, d, e, f);
    g_14185e468 && g_14185e468(0x989685f0, call.context, call.result);
    return call.result;
}
