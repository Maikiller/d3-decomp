extern const unsigned int g_lead[];
char *f(char *o, unsigned c) {
    int n; char *p;
    if (c < 0x80) n = 1;
    else if (c < 0x800) n = 2;
    else if (c < 0x10000) n = 3;
    else if (c < 0x200000) n = 4;
    else if (c < 0x4000000) n = 5;
    else if (c <= 0x7fffffff) n = 6;
    else { n = 2; c = 0xfffd; }
    p = o + n;
    o[n] = 0;
    switch (n) {
    case 6: *--p = (c & 0x3f) | 0x80; c >>= 6;
    case 5: *--p = (c & 0x3f) | 0x80; c >>= 6;
    case 4: *--p = (c & 0x3f) | 0x80; c >>= 6;
    case 3: *--p = (c & 0x3f) | 0x80; c >>= 6;
    case 2: *--p = (c & 0x3f) | 0x80; c >>= 6;
    case 1: *--p = c | *(const unsigned char *)&g_lead[n];
    }
    return o;
}
