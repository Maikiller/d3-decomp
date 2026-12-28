extern void sub_140af9710(int, int, void *);
extern void sub_140af9460(int, void *, void *);
extern char *g_141872a10;
extern void sub_140b04570(void *, void *);

void sub_140f326b0(char *p, void *output) {
    if (*(unsigned *)(p + 0x10) & 1)
        sub_140af9710(1, *(int *)(p + 0x20), output);
    unsigned flags = *(unsigned *)(p + 0x10) >> 1;
    if ((unsigned char)flags & 1) {
        void *value = *(void **)(p + 0x18);
        if (!value)
            value = *(void **)(g_141872a10 + 0x18);
        sub_140af9460(2, value, output);
    }
    char **field = (char **)(p + 0x8);
    char *extra = *field;
    if (extra && *(void **)(extra + 0x8))
        sub_140b04570(field, output);
}
