void sub_140506320(char *, unsigned);
char *sub_140502230(char *p, unsigned index) {
    if (index >= *(unsigned __int64 *)(p + 0x8))
        sub_140506320(p, index + 1);
    return *(char **)p + (unsigned __int64)index * 0x60;
}
