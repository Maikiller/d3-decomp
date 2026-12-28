extern "C" int sub_140b01e10(void *);
inline bool has(unsigned f, int i) { return (f >> i) & 1; }
extern "C" int sub_14092f520(char *p) {
    int size = 0;
    unsigned bits = *(unsigned *)(p + 0x10);
    if (bits & 0xff) {
        size += has(bits, 0) ? 9 : 0;
        if (has(bits, 1)) size += 9;
    }
    void **base = (void **)(p + 0x8);
    if (*base && *(void **)((char *)*base + 0x8)) size += sub_140b01e10(base);
    *(int *)(p + 0x14) = size;
    return size;
}
