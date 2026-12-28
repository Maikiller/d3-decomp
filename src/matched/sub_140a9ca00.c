void *sub_140a9ca00(void *r, char *first, char *last)
{
    for (; first != last; first += 0x100)
        ++*(int *)(first + 112);
    return r;
}
