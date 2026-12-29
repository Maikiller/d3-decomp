void sub_1403e3e30(char *, unsigned);
char *sub_1403e0e90(char *p, unsigned index) {
    if (index >= *(unsigned __int64 *)(p + 0x8))
        sub_1403e3e30(p, index + 1);
    return *(char **)p + (unsigned __int64)index * 0x10;
}
