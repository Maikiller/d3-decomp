extern void *sub_14072d460(int, void *, void *);
extern void *sub_140b046f0(void *, void *);
void *sub_140961510(char *p, void *out) {
    if (*(unsigned *)(p + 0x10) & 1)
        out = sub_14072d460(3, *(void **)(p + 0x18), out);
    char **extra = (char **)(p + 0x8);
    if (*extra && *(void **)(*extra + 0x8)) return sub_140b046f0(extra, out);
    return out;
}
