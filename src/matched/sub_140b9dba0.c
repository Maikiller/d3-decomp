extern void sub_140b84cc0(char *, unsigned);
char **sub_140b9dba0(char *p) {
    if (*(unsigned *)(p + 0x10) == *(unsigned *)(p + 0x14)) sub_140b84cc0(p, *(unsigned *)(p + 0x10) + 1);
    char **slot = (char **)*(char * *)(p + 0x8) + *(unsigned *)(p + 0x10);
    *slot = "";
    ++*(unsigned *)(p + 0x10);
    return slot;
}
