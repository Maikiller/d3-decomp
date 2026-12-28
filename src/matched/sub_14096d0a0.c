extern char *g_141808a80;
extern char *sub_14092f2b0(int, void *, char *);
extern char *sub_14072d460(int, void *, char *);
extern char *sub_140b046f0(char **, char *);
char *sub_14096d0a0(char *p, char *dst)
{
    unsigned *flags = (unsigned *)(p + 0x10);
    if ((*flags >> 0) & 1) {
        void *field = *(void **)(p + 0x18);
        if (!field)
            field = *(void **)(g_141808a80 + 0x18);
        dst = sub_14092f2b0(1, field, dst);
    }
    if ((unsigned char)(*flags >> 1) & 1)
        dst = sub_14072d460(2, *(void **)(p + 0x20), dst);
    if ((unsigned char)(*flags >> 2) & 1)
        dst = sub_14072d460(3, *(void **)(p + 0x28), dst);
    char *extra = *(char **)(p + 0x8);
    if (extra && *(void **)(extra + 0x8))
        return sub_140b046f0((char **)(p + 0x8), dst);
    return dst;
}
