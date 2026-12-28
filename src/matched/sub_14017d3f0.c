extern void *sub_140c7437a(void *, const void *, unsigned __int64);
int *sub_14017d3f0(const int *first, const int *last, int *dest)
{
    __int64 count = last - first;
    if (count) sub_140c7437a(dest, first, count * 4);
    return dest + count;
}
