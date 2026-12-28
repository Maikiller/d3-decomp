extern void sub_140175490(void *, int);
void sub_140888c40(void *a, char *p)
{
    sub_140175490(p, 0x38);
    *(int *)(p + 0x10) = 0;
    *(int *)(p + 0x14) = -1;
}
