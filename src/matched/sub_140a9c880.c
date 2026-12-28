void *sub_140a9c880(void *r, char *first, char *last)
{
    for (; first != last; first += 0x100)
        ++*(__int64 *)(first + 200);
    return r;
}
