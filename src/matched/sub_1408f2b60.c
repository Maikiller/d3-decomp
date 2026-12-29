inline bool has(char *p, unsigned bit) {
    return (*(unsigned *)(p + 0x10) & (1u << bit)) != 0;
}
typedef unsigned char Byte;
Byte *sub_140af8830(unsigned, Byte *);
Byte *sub_14072d4e0(int, void *, Byte *);
Byte *sub_14072d4e0(int, void *, Byte *);
Byte *sub_140b046f0(void *, Byte *);

inline Byte *writeValue(unsigned value, Byte *out) {
    if (value < 0x80) {
        *out = (Byte)value;
        return out + 1;
    }
    return sub_140af8830(value, out);
}

Byte *sub_1408f2b60(char *p, Byte *out) {
    if (has(p, 0)) {
        unsigned value = *(unsigned *)(p + 0x28);
        *out++ = 8;
        out = writeValue(value, out);
    }
    if (has(p, 1))
        out = sub_14072d4e0(2, *(void **)(p + 0x18), out);
    if (has(p, 2))
        out = sub_14072d4e0(3, *(void **)(p + 0x20), out);
    char *unknown = *(char **)(p + 8);
    if (unknown && *(__int64 *)(unknown + 8))
        return sub_140b046f0(p + 8, out);
    return out;
}
