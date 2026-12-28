extern void **device;
typedef void (*Method)(void *, void *, int, void *, void *, int);
void sub_140190750(void **p, int n, void *x, void *y, int z)
{
    (*(Method **)device)[39](device, *p, n, x, y, z);
}
