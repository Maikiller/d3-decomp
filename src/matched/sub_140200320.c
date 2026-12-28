extern int sub_140200290(void *);

int sub_140200320(char *p)
{
    if (!(p[24] & 4) || *(unsigned *)(p + 0xc84) - 1 > 2) return 0;
    return sub_140200290(p + 0xca0);
}
