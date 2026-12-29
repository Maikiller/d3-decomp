extern void sub_140735390(char *);
char *sub_1405224a0(char *p) {
    *(__int64 *)(p + 0) = -1;
    *(__int64 *)(p + 0x8) = 0;
    *(__int64 *)(p + 0xa4) = 0;
    *(int *)(p + 0x10) = -1;
    sub_140735390(p + 0x14);
    return p;
}
