extern void sub_1401ba4e0(char *, void *, char *);
char *sub_14042d780(char *p, char *a, char *b) {
    sub_1401ba4e0(p, *(void **)a, a + 0x8);
    sub_1401ba4e0(p + 0x208, *(void **)b, b + 0x8);
    return p;
}
