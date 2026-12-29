extern void sub_1401895e0(void *, void *, void *, void *, void *, int);
char *sub_1401897c0(char *p, void *a, void *b, void *c, void *d, int n) {
    sub_1401895e0(p, a, b, c, d, 1);
    *(int *)(p + 0x78) = n;
    return p;
}
