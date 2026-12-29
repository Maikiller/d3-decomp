void sub_140bf4360(char *, int);

char *sub_140bf32e0(char *p)
{
    unsigned *size = (unsigned *)(p + 0x10);
    if (*size == *(unsigned *)(p + 0x14))
        sub_140bf4360(p, *size + 1);
    unsigned index = *size;
    *size = index + 1;
    return *(char **)(p + 0x8) + (unsigned __int64)index * 9;
}
