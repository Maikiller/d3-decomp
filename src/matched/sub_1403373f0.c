extern char *sub_140175460(unsigned __int64);
char *sub_1403373f0(void *unused, char *src)
{
    char *a = sub_140175460(0x19);
    *(__int64 *)a = 0;
    *(int *)(a + 0x10) = 1;
    a[0x18] = *src;
    return a;
}
