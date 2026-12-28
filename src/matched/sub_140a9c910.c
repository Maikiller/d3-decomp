int *sub_140a9c910(int *r, char *first, char *last, int v)
{
    for (; first != last; first += 0x100)
        *(int *)(first + 128) += v;
    *r = v;
    return r;
}
