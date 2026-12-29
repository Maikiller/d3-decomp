void sub_140af9260(int, int, void *);
void sub_140af93d0(int, void *, void *);
void sub_140af9710(int, int, void *);
void sub_140b04570(void *, void *);
void sub_1408b0b60(char *p, void *out) {
    unsigned *flags = (unsigned *)(p + 0x10);
    if (*flags & 1)
        sub_140af9260(1, *(int *)(p + 0x20), out);
    unsigned bits1 = *flags >> 1;
    if ((unsigned char)bits1 & 1)
        sub_140af93d0(2, *(void * *)(p + 0x18), out);
    unsigned bits2 = *flags >> 2;
    if ((unsigned char)bits2 & 1)
        sub_140af9710(3, *(int *)(p + 0x24), out);
    unsigned bits3 = *flags >> 3;
    if ((unsigned char)bits3 & 1)
        sub_140af9710(4, *(int *)(p + 0x28), out);
    char **unknown = (char **)(p + 8);
    if (*unknown && *(__int64 *)(*unknown + 8)) sub_140b04570(unknown, out);
}
