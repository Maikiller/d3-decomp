extern void **device;
typedef void (*Method)(void *, void *, int, int, void *, void *, int);
void sub_14018d6a0(void **p, int x, int y, void *a, void *b, int z)
{
    (*(Method **)device)[57](device, *p, x, y, a, b, z);
}
