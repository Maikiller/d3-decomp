typedef void (*Method)(void *, void *, void *, int, int);
void *sub_140ec9df0(char **p, void *out, void **q, int flags)
{
    (*(Method *)(*p + 0x10))(p, out, *q, 0, flags);
    return out;
}
