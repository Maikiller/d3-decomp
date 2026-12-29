extern char g_14107ba2c;
extern int sub_14013df90(char *, char *, ...);
int sub_140eadfa0(char *s) {
    int value;
    if (!s || !*s) return 0;
    sub_14013df90(s, &g_14107ba2c, &value);
    return value;
}
