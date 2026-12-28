extern void *g_1416c5f28;
extern char *g_1416c5f20;
void *sub_1401ba3b0(void);
void sub_1402a8ee0(void *);
void sub_14048d6e0(void) {
    if (g_1416c5f28 && g_1416c5f20) {
        sub_1402a8ee0(sub_1401ba3b0());
        char *p = *(char **)(g_1416c5f20 + 0x8);
        if (p) {
            void (*fn)(void *) = *(void (**)(void *))p;
            if (fn)
                fn(p + 0x18);
        }
    }
}
