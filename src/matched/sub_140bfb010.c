extern unsigned sub_140bfb050(void *, unsigned*, unsigned);

char *sub_140bfb010(char *p, unsigned *key) {
    unsigned index = sub_140bfb050(p, key, (*(unsigned *)(p + 0x20) - 1) & *key);
    if (index != 0xffffffff)
        return (index * 0x10ui64) + *(char **)(p + 0x8);
    return 0;
}
