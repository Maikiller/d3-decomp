extern void *g_14166ef80;
extern char *sub_14036fb10(void);
extern void sub_1402ecfd0(int);
extern int sub_1402efc20(void);

void sub_1402e7990(void) {
    if (g_14166ef80) {
        char *p = *(char **)(sub_14036fb10() + 0x20);
        if (!*(void **)(p + 0x140)) {
            sub_1402ecfd0(0);
        }
        sub_1402efc20();
    }
}
