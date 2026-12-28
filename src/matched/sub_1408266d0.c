extern "C" {
void *sub_14072d3e0(int, int, void *);
void *sub_14072d460(int, void *, void *);
void *sub_140b046f0(void **, void *);
}
inline bool has_bit(const char *m, int i) { return (((const unsigned *)m)[i / 32] & (1u << (i % 32))) != 0; }
extern "C" void *sub_1408266d0(char *p, void *out) {
    if (p[0x10] & 1)
        out = sub_14072d3e0(0x1, *(int *)(p + 0x20), out);
    if (has_bit(p + 0x10, 1))
        out = sub_14072d460(0x2, *(void **)(p + 0x18), out);
    void **base = (void **)(p + 0x8);
    if (*base && *(void **)((char *)*base + 0x8))
        return sub_140b046f0(base, out);
    return out;
}
