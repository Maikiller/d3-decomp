__forceinline bool has_2(char *p) { return (*(unsigned *)(p + 0x10) & 2u) != 0; }
__forceinline bool has_3(char *p) { return (*(unsigned *)(p + 0x10) & 4u) != 0; }
extern "C" {
    unsigned char *sub_140b046f0(void *, unsigned char *);
    unsigned char *sub_14072d460(int, void *, unsigned char *);
    unsigned char *sub_140af8830(unsigned, unsigned char *);
    unsigned char *sub_14072d460(int, void *, unsigned char *);

    unsigned char *sub_14094b860(char *p, unsigned char *out) {
        if (*(unsigned char *)(p + 0x10) & 1) {
            out = sub_14072d460(1, *(void **)(p + 0x18), out);
        }
        if (has_2(p)) {
            unsigned value = *(unsigned *)(p + 0x28);
            *out++ = 0x10;
            if (value < 0x80)
                *out++ = (unsigned char)value;
            else
                out = sub_140af8830(value, out);
        }
        if (has_3(p)) {
            out = sub_14072d460(3, *(void **)(p + 0x20), out);
        }
        char *unknown = *(char **)(p + 8);
        if (unknown && *(void **)(unknown + 8))
            return sub_140b046f0(p + 8, out);
        return out;
    }
}
