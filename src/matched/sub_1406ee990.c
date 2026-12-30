extern int sub_1406ecc40(void);
extern int g_141707b10;
extern char ***(*g_140fc18f0)(int);
int sub_1406ee990(void) {
    if (sub_1406ecc40()) {
        char *p = *(char **)(**g_140fc18f0(g_141707b10) + 0x1f8);
        if (p) return *(int *)(p + 0xa0);
    }
    return 0;
}
