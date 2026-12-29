void sub_140920c30(void *, void *, void *, void *, void *);
char *sub_14010e1b0(void *);

void sub_140920d20(void *a, void *b, void *c, void *d, int value, void *obj) {
    sub_140920c30(a, b, c, d, obj);
    char *p = sub_14010e1b0(obj);
    *(int *)(p + 0x10) |= 0x10;
    *(int *)(p + 0x2c) = value;
}
