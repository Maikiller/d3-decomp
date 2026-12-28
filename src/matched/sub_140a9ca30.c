int *sub_140a9ca30(int *r, char *first, char *last, int v)
{
    for (; first != last; first += 0x100)
        *(int *)(first + 120) += v;
    *r = v;
    return r;
}
