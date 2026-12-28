extern const unsigned char g_len[];
extern const unsigned g_off[];
unsigned f(const unsigned char **pp) {
    const unsigned char *p = *pp;
    unsigned c = 0, b = *p++;
    unsigned n = g_len[b];
    *pp += n;
    switch (n - 1) {
    case 5: c = b; b = *p++; c <<= 6; if ((b & 0xc0) != 0x80) return 0xfffd;
    case 4: c += b; b = *p++; c <<= 6; if ((b & 0xc0) != 0x80) return 0xfffd;
    case 3: c += b; b = *p++; c <<= 6; if ((b & 0xc0) != 0x80) return 0xfffd;
    case 2: c += b; b = *p++; c <<= 6; if ((b & 0xc0) != 0x80) return 0xfffd;
    case 1: c += b; b = *p++; c <<= 6; if ((b & 0xc0) != 0x80) return 0xfffd;
    case 0: c += b - g_off[n];
    }
    return c;
}
