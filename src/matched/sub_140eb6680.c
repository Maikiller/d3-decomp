void sub_140eb6490(void *);

void *sub_140eb6680(char *p, int n)
{
    sub_140eb6490(p);
    *(__int64 *)(p + 0x8) = n;
    *(int *)p = 0x4;
    return p;
}
