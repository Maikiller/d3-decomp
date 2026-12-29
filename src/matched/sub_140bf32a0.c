extern void sub_140bf4330(void *, unsigned);

void *sub_140bf32a0(void *p)
{
    unsigned count = (*(unsigned *)((char *)p + 0x10));
    if (count == (*(unsigned *)((char *)p + 0x14)))
        sub_140bf4330(p, count + 1);
    int *entry = (int *)((char *)(*(void **)((char *)p + 0x8)) + (__int64)(*(unsigned *)((char *)p + 0x10)) * 0x104);
    *entry = 0;
    ++(*(unsigned *)((char *)p + 0x10));
    return entry;
}
