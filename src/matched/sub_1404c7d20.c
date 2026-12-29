char *sub_1404cc720(int);
int sub_1404c7d20(char *p, int *out) {
    char *q = sub_1404cc720(*(int *)(p + 0xc8));
    if (!q) return 0;
    *out = *(int *)(q + 0x2a0);
    return 1;
}
