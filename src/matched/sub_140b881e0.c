unsigned sub_140c1e850(void *, int, int);
unsigned sub_140b88340(void *, void *, unsigned);

char *sub_140b881e0(char *p, void *key)
{
    unsigned h = sub_140c1e850(key, 0x9, 0);
    unsigned i = sub_140b88340(p, key, (*(unsigned *)(p + 0x20) - 1) & h);
    if (i != 0xffffffff)
        return *(char **)(p + 0x8) + (unsigned __int64)i * 0x60;
    return 0;
}
