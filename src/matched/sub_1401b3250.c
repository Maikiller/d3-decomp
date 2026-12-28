void sub_140175490(void *, int);
void sub_1401b3250(void *a, char *s)
{
    sub_140175490(s, 0x270);
    *(int *)(s + 0x14) = 0x400;
    *(int *)(s + 0x10) = 0;
    *(__int64 *)(s + 0x20) = 0;
    *(int *)(s + 0x18) = 0x400;
}
