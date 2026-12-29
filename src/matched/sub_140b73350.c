void *sub_140179050(char *, int);

bool sub_140b73350(char *p)
{
    char *q = *(char **)(p + 0x58);
    return *(void **)(p + 0x80) != sub_140179050(*(char **)(q + 0x28) + 0x10, 5);
}
