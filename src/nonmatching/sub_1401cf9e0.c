extern void sub_1401cfa80(void *);

char *sub_1401cf9e0(char *p)
{
    __int64 *a = (__int64 *)p;
    a[0] = a[1] = a[2] = a[3] = 0;
    *(int *)(p + 32) = 0;
    sub_1401cfa80(p + 36);
    sub_1401cfa80(p + 44);
    return p;
}
