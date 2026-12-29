void sub_140b7cbf0(char *, unsigned);
char *sub_140b7c900(char *p, unsigned index) {
    unsigned n = *(int *)(p + 0x24);
    if (n == *(int *)(p + 0x28)) sub_140b7cbf0(p, *(int *)(p + 0x28) * 2);
    ((unsigned *)*(char **)(p + 0x10))[n] = ((unsigned *)*(char **)(p + 0x0))[index];
    ((unsigned *)*(char **)(p + 0x0))[index] = n;
    ++*(int *)(p + 0x24);
    return *(char **)(p + 0x8) + (unsigned __int64)n * 0x28;
}
