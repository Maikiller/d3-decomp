__forceinline bool has_2(char *p) { return (*(unsigned *)(p + 0x10) & 2u) != 0; }
__forceinline bool has_3(char *p) { return (*(unsigned *)(p + 0x10) & 4u) != 0; }
extern "C" {
    unsigned char *sub_140b046f0(void *, unsigned char *);
    unsigned char *sub_140752130(int, int, unsigned char *);
    unsigned char *sub_1407521a0(int, int, unsigned char *);
    unsigned char *sub_140af8830(unsigned, unsigned char *);

    unsigned char *sub_140873c90(char *p, unsigned char *out) {
        if (*(unsigned char *)(p + 0x10) & 1) {
            out = sub_140752130(1, *(int *)(p + 0x18), out);
        }
        if (has_2(p)) {
            out = sub_1407521a0(2, *(int *)(p + 0x1c), out);
        }
        if (has_3(p)) {
            unsigned value = *(unsigned *)(p + 0x20);
            *out++ = 0x18;
            if (value < 0x80)
                *out++ = (unsigned char)value;
            else
                out = sub_140af8830(value, out);
        }
        char *unknown = *(char **)(p + 8);
        if (unknown && *(void **)(unknown + 8))
            return sub_140b046f0(p + 8, out);
        return out;
    }
}
