typedef int (*Method)(void *);
void sub_1408e4a50(char *p, int *src) {
    *(int *)(p + 0x14) = src[0];
    *(int *)(p + 0x18) = src[1];
    Method **obj = *(Method ***)(p + 0x38);
    *(int *)(p + 0xc) = (*obj)[0x78 / sizeof(Method)](obj) + *(int *)(p + 0x10);
}
