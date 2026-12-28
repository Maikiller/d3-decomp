extern void *g_1416c5f28;
extern char **g_1416c5f20;
extern void *sub_1401ba3b0(void);
extern void sub_1402a8ee0(void *);

void sub_14048d040(void) {
    if (g_1416c5f28 && g_1416c5f20) {
        sub_1402a8ee0(sub_1401ba3b0());
        char *p = *g_1416c5f20;
        if (p) {
            void (*fn)(void *) = *(void (**)(void *))p;
            if (fn)
                fn(p + 0x18);
        }
    }
}
