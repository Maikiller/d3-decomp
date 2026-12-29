__forceinline bool has1(unsigned flags) { return (flags >> 1) & 1; }
__forceinline bool has2(unsigned flags) { return (flags >> 2) & 1; }
__forceinline bool has3(unsigned flags) { return (flags >> 3) & 1; }
void sub_140af9260(int, unsigned , void *);
void sub_140af9630(int, unsigned long long , void *);
void sub_140b04570(void *, void *);
void sub_140824af0(char *p, void *out) {
    if (*(unsigned char *)(p + 0x10) & 1) sub_140af9260(0x1, *(int *)(p + 0x30), out);
    if (has1(*(unsigned *)(p + 0x10))) sub_140af9630(0x2, *(unsigned long long *)(p + 0x18), out);
    if (has2(*(unsigned *)(p + 0x10))) sub_140af9630(0x3, *(unsigned long long *)(p + 0x20), out);
    if (has3(*(unsigned *)(p + 0x10))) sub_140af9630(0x4, *(unsigned long long *)(p + 0x28), out);
    char *extra = *(char **)(p + 0x8);
    if (extra && *(void **)(extra + 0x8)) sub_140b04570(p + 0x8, out);
}
