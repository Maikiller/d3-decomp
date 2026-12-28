extern void sub_140175490(void *, int);
void sub_1408825e0(void *a, char *p)
{
    sub_140175490(p, 0x20);
    *(int *)(p + 0xc) = 0;
    *(long long *)(p + 0x10) = 0;
    *(int *)(p + 0x1c) = 0;
}
