extern char *sub_140752130(int, int, char *);
extern char *sub_140b046f0(void *, char *);

char *sub_14084e490(char *p, char *out) {
    if (*(unsigned *)(p + 0x10) & 1)
        out = sub_140752130(1, *(int *)(p + 0x18), out);
    unsigned flags = *(unsigned *)(p + 0x10) >> 1;
    if ((unsigned char)flags & 1)
        out = sub_140752130(2, *(int *)(p + 0x1c), out);
    char **field = (char **)(p + 0x8);
    char *extra = *field;
    if (extra && *(void **)(extra + 0x8))
        return sub_140b046f0(field, out);
    return out;
}
