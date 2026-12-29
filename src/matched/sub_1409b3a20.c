typedef unsigned char Byte;
extern Byte *sub_140af8830(unsigned, Byte *);
extern Byte *sub_140b046f0(void *, Byte *);
extern Byte *sub_140af8720(unsigned __int64, Byte *);

__forceinline bool has_1(char *p) { return (*(unsigned *)(p + 0x10) & 2u) != 0; }
__forceinline bool has_2(char *p) { return (*(unsigned *)(p + 0x10) & 4u) != 0; }
__forceinline bool has_3(char *p) { return (*(unsigned *)(p + 0x10) & 8u) != 0; }
Byte *sub_1409b3a20(char *p, Byte *out) {
    if (*(unsigned char *)(p + 0x10) & 1) {
        unsigned value = *(unsigned *)(p + 0x18);
        *out++ = 0x8;
        if (value < 0x80) *out++ = (Byte)value;
        else out = sub_140af8830(value, out);
    }
    if (has_1(p)) {
        unsigned value = *(unsigned *)(p + 0x1c);
        *out++ = 0x10;
        if (value < 0x80) *out++ = (Byte)value;
        else out = sub_140af8830(value, out);
    }
    if (has_2(p)) {
        unsigned value = *(unsigned *)(p + 0x28);
        *out++ = 0x18;
        if (value < 0x80) *out++ = (Byte)value;
        else out = sub_140af8830(value, out);
    }
    if (has_3(p)) {
        unsigned __int64 value = *(unsigned __int64 *)(p + 0x20);
        *out++ = 0x22;
        out = sub_140af8720(value, out);
    }
    char *ext = *(char **)(p + 8);
    if (ext && *(void **)(ext + 8)) return sub_140b046f0(p + 8, out);
    return out;
}
