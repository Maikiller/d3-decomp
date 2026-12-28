void *sub_140a9c660(void *r, char *first, char *last)
{
    for (; first != last; first += 0x100)
        ++*(int *)(first + 108);
    return r;
}
