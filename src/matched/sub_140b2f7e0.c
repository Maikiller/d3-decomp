typedef unsigned __int64 u64;
extern "C" void *memcpy(void *, const void *, u64);
extern "C" u64 sub_140b2fc10(void *, u64);
extern "C" bool sub_140b2f7e0(char *self, unsigned n) {
    u64 size = (u64)n << 5;
    char *top = *(char **)(self + 0x38) - size;
    *(char **)(self + 0x38) = top;
    void *g = *(void **)(self + 0x10);
    *(unsigned short *)(top - 2) = 3;
    if (n) {
        u64 p = sub_140b2fc10(g, size);
        *(u64 *)(top - 8) = (*(u64 *)(top - 8) & 0xffff000000000000ULL) | p;
        memcpy((void *)p, top, size);
    } else {
        *(u64 *)(top - 8) &= 0xffff000000000000ULL;
    }
    *(unsigned *)(top - 0xc) = n;
    *(unsigned *)(top - 0x10) = n;
    return true;
}
