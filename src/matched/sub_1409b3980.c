void sub_140af9710(int, int, void *);
void sub_140af9630(int, __int64, void *);
void sub_140b04570(void *, void *);
inline bool has(unsigned bits, int bit) { return (bits >> bit) & 1; }
void sub_1409b3980(char *p, void *out) {
    if (has(*(unsigned *)(p + 0x10), 0)) sub_140af9710(1, *(int *)(p + 0x18), out);
    if (has(*(unsigned *)(p + 0x10), 1)) sub_140af9710(2, *(int *)(p + 0x1c), out);
    if (has(*(unsigned *)(p + 0x10), 2)) sub_140af9710(3, *(int *)(p + 0x28), out);
    if (has(*(unsigned *)(p + 0x10), 3)) sub_140af9630(4, *(__int64 *)(p + 0x20), out);
    char *fields = *(char **)(p + 0x8);
    if (fields && *(void **)(fields + 0x8)) sub_140b04570(p + 0x8, out);
}
