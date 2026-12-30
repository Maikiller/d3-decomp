extern char * g_1416c5c78;
int sub_14045bf40(void);
int sub_14045bec0(void) {
    char * p = g_1416c5c78;
    if (!p) return 0;
    if (sub_14045bf40()) return *(int *)(p + 0x65e8);
    return *(int *)(p + 0x59a8);
}
