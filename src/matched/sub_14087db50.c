void sub_140175490(void *, int);
void sub_14087db50(void *a, char *s)
{
    sub_140175490(s, 0x120);
    *(int *)(s + 0x20) = -1;
    *(__int64 *)(s + 0x50) = 0;
    *(int *)(s + 0x5c) = 0;
    *(int *)(s + 0x2c) = 0;
}
