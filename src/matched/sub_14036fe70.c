extern unsigned g_141672fac;
extern void *g_141672fa0;
unsigned sub_1406ebd00(void);
void sub_1404a20d0(void *);
void sub_14036fe70(void) {
    unsigned elapsed = sub_1406ebd00() - g_141672fac;
    if (!g_141672fac || elapsed) {
        g_141672fac = sub_1406ebd00();
        sub_1404a20d0(*(void * *)((char *)g_141672fa0 + 0x20));
    }
}
