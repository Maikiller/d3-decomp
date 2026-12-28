static inline bool has(char *p, int bit) { return (*(unsigned *)(p + 0x10) >> bit) & 1; }
void sub_140af93d0(int, void *, void *);
void sub_140af9630(int, void *, void *);
void sub_140b04570(void *, void *);
void sub_1407bd670(char *p, void *out) {
    if (has(p, 0))
        sub_140af93d0(1, *(void **)(p + 0x18), out);
    if (has(p, 1))
        sub_140af9630(2, *(void **)(p + 0x20), out);
    if (has(p, 2))
        sub_140af9630(3, *(void **)(p + 0x28), out);
    char *field = *(char **)(p + 0x8);
    if (field && *(__int64 *)(field + 0x8))
        sub_140b04570(p + 0x8, out);
}
