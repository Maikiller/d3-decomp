void sub_140175490(void *, int);
void sub_140888260(void *a, char *s)
{
    sub_140175490(s, 0x20);
    *(int *)(s + 0xc) = -1;
    *(__int64 *)(s + 0x10) = 0;
    *(int *)(s + 0x1c) = 0;
}
