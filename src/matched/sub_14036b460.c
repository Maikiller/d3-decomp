extern void (*g_141672b20)(void *);
extern void sub_14036b3b0(void);
extern void *sub_1401ba3b0(void);
void sub_14036b460(void) {
    void (*fn)(void *) = g_141672b20;
    sub_14036b3b0();
    if (fn) fn(sub_1401ba3b0());
}
