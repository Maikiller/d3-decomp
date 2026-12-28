int *sub_140a9c690(int *r, char *first, char *last, int v)
{
    for (; first != last; first += 0x100)
        *(int *)(first + 28) += v;
    *r = v;
    return r;
}
