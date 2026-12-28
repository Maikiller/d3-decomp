void *sub_140a9c5a0(void *r, char *first, char *last)
{
    for (; first != last; first += 0x100)
        ++*(int *)(first + 116);
    return r;
}
