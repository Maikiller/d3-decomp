extern char *sub_1401ba3b0(void);
extern void sub_1401ba4e0(char *, void *, char *);
char *sub_14042d800(char *p) {
    char *a = sub_1401ba3b0();
    sub_1401ba4e0(p, *(void **)a, a + 0x8);
    char *b = sub_1401ba3b0();
    sub_1401ba4e0(p + 0x208, *(void **)b, b + 0x8);
    return p;
}
