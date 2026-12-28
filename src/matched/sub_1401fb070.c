extern void dispatch(void);

void sub_1401fb070(char *p)
{
    __int64 pair;
    void **table = *(void ***)p;
    ((void (*)(void *, void *))table[40])(p, &pair);
    table = *(void ***)p;
    ((void (*)(void *, void *, void *))table[29])(p, p + 0x4fc, &pair);
}
