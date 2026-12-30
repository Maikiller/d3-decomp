extern char g_140fc6ead[];
extern void sub_140b9e9b0(char *, unsigned);
void sub_140bc8af0(char *p) {
    unsigned *count = (unsigned *)(p + 0x10);
    if (*count == *(unsigned *)(p + 0x14)) sub_140b9e9b0(p, *count + 1);
    char **entry = (char **)(*(char **)(p + 8) + (__int64)*count * 0x10);
    entry[0] = g_140fc6ead;
    entry[1] = g_140fc6ead;
    ++*count;
}
