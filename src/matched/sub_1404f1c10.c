char *sub_14036fb10(void);
int sub_140345010(void *);
int sub_1404f1c10(void *ctx, int x) {
    char *p = *(char **)(sub_14036fb10() + 0x20);
    void *q = *(void **)(p + 0x130);
    if (q && sub_140345010(q)) return !x;
    return 1;
}
