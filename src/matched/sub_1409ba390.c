inline unsigned char has(unsigned flags, int bit) {
    return (flags >> bit) & 1;
}
extern "C" void sub_140af92f0(int, void *, void *);
extern "C" void sub_140af9140(int, void *, void *);
extern "C" void sub_140b04570(void *, void *);
extern "C" void sub_1409ba390(char *p, void *out) {
    if (*(unsigned char *)(p + 0x10) & 1)
        sub_140af92f0(1, *(void **)(p + 0x18), out);
    if (has(*(unsigned *)(p + 0x10), 1))
        sub_140af9140(2, *(void **)(p + 0x20), out);
    char **extra = (char **)(p + 0x8);
    if (*extra && *(void **)(*extra + 0x8)) sub_140b04570(extra, out);
}
