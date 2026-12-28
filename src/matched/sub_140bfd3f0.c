extern void sub_140bfd5b0(char *, unsigned);

void *sub_140bfd3f0(char *p, unsigned slot) {
    unsigned index = *(unsigned *)(p + 0x24);
    unsigned capacity = *(unsigned *)(p + 0x28);
    if (index == capacity)
        sub_140bfd5b0(p, capacity * 2);
    (*(unsigned **)(p + 0x10))[index] = (*(unsigned **)p)[slot];
    (*(unsigned **)p)[slot] = index;
    ++*(unsigned *)(p + 0x24);
    return *(char **)(p + 0x8) + (unsigned __int64)index * 0x10;
}
