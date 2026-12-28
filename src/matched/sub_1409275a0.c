typedef void (*Method)(void *, int, int, void **);

void *sub_1409275a0(Method **p)
{
    void *result = 0;
    (*p)[0x20 / 8](p, 0, 0, &result);
    return result;
}
