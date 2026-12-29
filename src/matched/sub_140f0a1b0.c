__forceinline bool has_2(char *p) { return (*(unsigned *)(p + 0x10) & 2u) != 0; }
__forceinline bool has_3(char *p) { return (*(unsigned *)(p + 0x10) & 4u) != 0; }
extern "C" {
    unsigned char *sub_140b046f0(void *, unsigned char *);
    unsigned char *sub_1407839c0(int, void *, unsigned char *);
    extern char *g_1418721b0;
    unsigned char *sub_14072d4e0(int, void *, unsigned char *);
    unsigned char *sub_1407520c0(int, unsigned char, unsigned char *);

    unsigned char *sub_140f0a1b0(char *p, unsigned char *out) {
        if (*(unsigned char *)(p + 0x10) & 1) {
            void *value = *(void **)(p + 0x18);
            if (!value) value = *(void **)(g_1418721b0 + 0x18);
            out = sub_1407839c0(1, value, out);
        }
        if (has_2(p)) {
            out = sub_14072d4e0(2, *(void **)(p + 0x20), out);
        }
        if (has_3(p)) {
            out = sub_1407520c0(3, *(unsigned char *)(p + 0x28), out);
        }
        char *unknown = *(char **)(p + 8);
        if (unknown && *(void **)(unknown + 8))
            return sub_140b046f0(p + 8, out);
        return out;
    }
}
