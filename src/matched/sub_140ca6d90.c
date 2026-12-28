char *sub_140ca6d90(char *out, int size, const unsigned char *in)
{
    int n = 0;
    while (*in) {
        unsigned char c;
        if (n >= size - 2)
            break;
        c = *in++;
        if (c < 0x80) {
            out[n++] = c;
        } else {
            out[n++] = (c >> 6) | 0xc0;
            out[n++] = (c & 0x3f) | 0x80;
        }
    }
    out[n] = 0;
    return out;
}
