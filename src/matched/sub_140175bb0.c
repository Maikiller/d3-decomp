extern void *sub_1401757a0(int, int, int, int);
void **sub_140175bb0(void **p, int n, int flags)
{
    *p = sub_1401757a0(n, 4, 0, flags & 1);
    return p;
}
