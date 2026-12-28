extern __int64 g_1413e1fe0;

char *sub_1401ff560(char *p)
{
    __int64 *a = (__int64 *)p;
    a[3] = -1;
    a[0] = a[1] = a[2] = 0;
    a[3] = g_1413e1fe0;
    *(int *)(p + 32) = -1;
    return p;
}
