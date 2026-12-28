typedef unsigned char Byte;
Byte *sub_140af8830(unsigned, Byte *);
Byte *sub_140b046f0(char **, Byte *);
Byte *sub_1408268c0(char *p, Byte *out) {
    if (p[0x10] & 1) {
        unsigned value = *(unsigned *)(p + 0x18);
        *out++ = 16;
        if (value < 0x80)
            *out++ = (Byte)value;
        else
            out = sub_140af8830(value, out);
    }
    char **field = (char **)(p + 0x8);
    if (*field && *(void **)(*field + 0x8))
        return sub_140b046f0(field, out);
    return out;
}
