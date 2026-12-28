extern void sub_14016d990(void *, void *, unsigned, unsigned);
void sub_1401707a0(char **p)
{
    unsigned n = *(unsigned *)(p + 11);
    sub_14016d990(p[8], *p - n, *(unsigned *)(p + 2) - *(unsigned *)(p + 1) + n, n);
    *p = p[8] + *(unsigned *)(p + 11);
}
