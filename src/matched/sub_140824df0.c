inline unsigned char has(unsigned flags, int bit) {
    return (flags >> bit) & 1;
}
extern "C" void sub_140af9520(int, void *, void *);
extern "C" void sub_140af9520(int, void *, void *);
extern "C" void sub_140b04570(void *, void *);
extern "C" void sub_140824df0(char *p, void *out) {
    if (*(unsigned char *)(p + 0x10) & 1)
        sub_140af9520(1, *(void **)(p + 0x18), out);
    if (has(*(unsigned *)(p + 0x10), 1))
        sub_140af9520(2, *(void **)(p + 0x20), out);
    char **extra = (char **)(p + 0x8);
    if (*extra && *(void **)(*extra + 0x8)) sub_140b04570(extra, out);
}
