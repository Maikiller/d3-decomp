inline unsigned char has(unsigned flags, int bit) {
    return (flags >> bit) & 1;
}
extern "C" char *g_14178f688;
extern "C" void *sub_140747de0(int, void *, void *);
extern "C" void *sub_14072d4e0(int, void *, void *);
extern "C" void *sub_140b046f0(void *, void *);
extern "C" void *sub_1407c1940(char *p, void *out) {
    if (*(unsigned char *)(p + 0x10) & 1) {
        void *v = *(void **)(p + 0x18);
        if (!v) v = *(void **)(g_14178f688 + 0x18);
        out = sub_140747de0(1, v, out);
    }
    if (has(*(unsigned *)(p + 0x10), 1))
        out = sub_14072d4e0(2, *(void **)(p + 0x20), out);
    char **extra = (char **)(p + 0x8);
    if (*extra && *(void **)(*extra + 0x8)) return sub_140b046f0(extra, out);
    return out;
}
