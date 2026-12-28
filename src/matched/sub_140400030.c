void *sub_140c7437a(void *, const void *, size_t);
typedef struct { char bytes[0x20]; } Item;
Item *sub_140400030(Item *first, Item *last, Item *dst)
{
    size_t n = last - first;
    if (n) sub_140c7437a(dst, first, n * sizeof(Item));
    return dst + n;
}
