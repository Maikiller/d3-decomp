char *sub_1406deb60(void);
char *sub_1406e4740(char *, int);
int sub_1406de5b0(void) {
    char *p = sub_1406deb60();
    if (!p) return 0;
    return *(int *)(sub_1406e4740(p, 1) + 0x134);
}
