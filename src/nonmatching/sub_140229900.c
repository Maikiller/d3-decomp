extern char * sub_1401983c0(char *);

int sub_140229900(char *self, unsigned *src)
{
    int flag = (*(unsigned *)(sub_1401983c0(self + 0xc98) + 0x4d0) >> 10) & 1;
    unsigned key = *src;
    if (((key - 6) & ~2u) == 0)
        return flag;
    if (((key - 16) & ~2u) == 0)
        return !flag;
    return 1;
}
