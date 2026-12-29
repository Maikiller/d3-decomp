extern void **sub_1402a21d0(void **, void **, void *);
bool sub_140665be0(void *x, char *p)
{
    void **start = *(void ***)p;
    void **end = start + *(__int64 *)(p + 8);
    return sub_1402a21d0(start, end, x) != end;
}
