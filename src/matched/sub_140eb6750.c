extern void sub_140eb6490(void *, unsigned);
char *sub_140eb6750(char *p, unsigned n)
{
    sub_140eb6490(p, n);
    *(int *)p = 2;
    *(__int64 *)(p + 8) = n;
    return p;
}
