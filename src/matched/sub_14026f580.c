extern int sub_14026eca0(void *, void *, void *, void *, int *, int *, int *);

int sub_14026f580(void *a, void *b, void *c, void *d, int *x, int *y, int *z)
{
    *x = *y = *z = 0;
    return sub_14026eca0(a, b, c, d, x, y, z) != 0;
}
