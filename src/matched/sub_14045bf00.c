extern char *g_1416c5c78;
extern int sub_14045bf40(void);
char *sub_14045bf00(void) {
    char *p = g_1416c5c78;
    if (!p) return 0;
    if (sub_14045bf40()) return p + 0x220;
    return p + 0x1f8;
}
