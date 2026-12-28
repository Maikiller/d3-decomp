extern "C" void *sub_14084f100(int, void *, void *), *sub_14072d4e0(int, void *, void *);
extern "C" void *sub_140b046f0(void **, void *);

inline bool hasSecond(unsigned flags) { return (flags >> 1) & 1; }
extern "C" void *sub_140f1c980(char *p, void *out) {
    if (p[0x10] & 1)
        out = sub_14084f100(3, *(void **)(p + 0x18), out);
    if (hasSecond(*(unsigned *)(p + 0x10)))
        out = sub_14072d4e0(4, *(void **)(p + 0x20), out);
    void **base = (void **)(p + 0x8);
    if (*base && *(void **)((char *)*base + 0x8))
        return sub_140b046f0(base, out);
    return out;
}
