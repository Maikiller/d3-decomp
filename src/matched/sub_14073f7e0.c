extern int g_141707b10;
extern char ***(*g_140fc18f0)(int);
int sub_14071be60(void), sub_14073f780(void);
int sub_14073f7e0(void) {
    char *p = **g_140fc18f0(g_141707b10);
    int n = *(int *)(p + 0xc);
    if (n > 0) return n;
    if (sub_14071be60()) return 1;
    return sub_14073f780();
}
