extern char *g_14166ef80;
extern char *sub_14036fb10(void);
extern int sub_1405242e0(void *);
int sub_1402eaca0(void) {
    if (!g_14166ef80) return 0;
    char *p = *(char **)(sub_14036fb10() + 0x20);
    return sub_1405242e0(*(void **)(p + 0x20)) - *(int *)(g_14166ef80 + 0x340);
}
