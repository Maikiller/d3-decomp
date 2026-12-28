void *sub_140a9c570(void *r, char *first, char *last)
{
    for (; first != last; first += 0x100)
        ++*(int *)(first + 104);
    return r;
}
