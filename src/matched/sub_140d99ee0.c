extern char g_1411be7a0[];
extern void **sub_140d6d380(void *, char *);
int sub_140d99ee0(char *p) {
    void **v = sub_140d6d380(*(char **)(p + 8), g_1411be7a0);
    if (!v) return 0xb;
    *(void **)(p + 0x38) = *v;
    return 0;
}
