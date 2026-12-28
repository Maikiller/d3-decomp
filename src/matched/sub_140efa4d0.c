inline unsigned char has(unsigned flags, int bit) {
    return (flags >> bit) & 1;
}
extern "C" char *g_141872058;
extern "C" void *sub_1407839c0(int, void *, void *);
extern "C" void *sub_14072d460(int, void *, void *);
extern "C" void *sub_140b046f0(void *, void *);
extern "C" void *sub_140efa4d0(char *p, void *out) {
    if (*(unsigned char *)(p + 0x10) & 1) {
        void *v = *(void **)(p + 0x18);
        if (!v) v = *(void **)(g_141872058 + 0x18);
        out = sub_1407839c0(1, v, out);
    }
    if (has(*(unsigned *)(p + 0x10), 1))
        out = sub_14072d460(2, *(void **)(p + 0x20), out);
    char **extra = (char **)(p + 0x8);
    if (*extra && *(void **)(*extra + 0x8)) return sub_140b046f0(extra, out);
    return out;
}
