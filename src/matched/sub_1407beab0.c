void *sub_1407520c0(int, unsigned char, void *);
void *sub_140b046f0(void *, void *);
void *sub_1407beab0(char *p, void *stream)
{
    if (p[0x10] & 1)
        stream = sub_1407520c0(1, *(unsigned char *)(p + 0x18), stream);
    char *item = *(char **)(p + 0x8);
    if (item && *(void **)(item + 0x8))
        return sub_140b046f0(p + 0x8, stream);
    return stream;
}
