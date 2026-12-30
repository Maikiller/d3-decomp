extern char **g_1416c5f08;
void *sub_1401ba3b0(void);
void sub_1402a8d10(void *);
void sub_14048c1d0(void) {
    sub_1402a8d10(sub_1401ba3b0());
    if (g_1416c5f08 && *g_1416c5f08) {
        char *p = *g_1416c5f08;
        void (*fn)(char *) = *(void (**)(char *))p;
        if (fn) fn(p + 0x18);
    }
}
