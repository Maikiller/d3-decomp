int *sub_140a9c9a0(int *r, char *first, char *last, int v)
{
    for (; first != last; first += 0x100)
        *(int *)(first + 132) += v;
    *r = v;
    return r;
}
