void sub_140175490(char *, int);

void sub_1408d4100(char *p)
{
    sub_140175490(p, 0x24);
    *(int *)p = -1;
    *(__int64 *)(p + 0x8) = -1;
    *(int *)(p + 0x20) = 0;
}
