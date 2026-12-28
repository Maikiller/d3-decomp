char *sub_140752130(int, int, char *);
char *sub_140b046f0(char **, char *);
char *sub_140874130(char *p, char *out) {
    if (p[0x10] & 1)
        out = sub_140752130(1, *(int *)(p + 0x18), out);
    char **field = (char **)(p + 0x8);
    if (*field && *(void **)(*field + 0x8))
        return sub_140b046f0(field, out);
    return out;
}
