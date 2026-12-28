char *G(void *a);
int sub_14024e1a0(void *a)
{
    char *p = G(a);
    if (!p)
        return -1;
    return *(int *)(p + 0x13c + (__int64)*(int *)(p + 0x144) * 4);
}
