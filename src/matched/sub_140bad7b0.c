void sub_140badd50(void *, unsigned);
char *sub_140bad7b0(char *p, unsigned index)
{
    unsigned *count = (unsigned *)(p + 0x24);
    unsigned slot = *count;
    unsigned capacity = *(unsigned *)(p + 0x28);
    if (slot == capacity)
        sub_140badd50(p, capacity * 2);
    (*(unsigned **)(p + 0x10))[slot] = (*(unsigned **)p)[index];
    (*(unsigned **)p)[index] = slot;
    ++*count;
    return *(char **)(p + 0x8) + (size_t)slot * 0x20;
}
