char *sub_140e051e0(void *, void *, void *);

char sub_140e06280(char *p, void *key, void *ctx)
{
    char *end = *(char **)(p + 0x80) + *(__int64 *)(p + 0x88) * 0x28;
    return sub_140e051e0(p, key, ctx) != end;
}
