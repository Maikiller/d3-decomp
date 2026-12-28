extern const char g_d10[];
extern const char *strchr(const char *s, int c);
int f(const char *s, unsigned *out) {
    unsigned char ip[4]; unsigned char *p = ip;
    int saw = 0, oct = 0, c;
    *p = 0;
    while ((c = *s++) != 0) {
        const char *d = strchr(g_d10, c);
        if (d) {
            unsigned v = *p * 10 + (unsigned)(d - g_d10);
            if (saw && *p == 0) return 0;
            if (v > 255) return 0;
            *p = (unsigned char)v;
            if (!saw) { if (++oct > 4) return 0; saw = 1; }
        } else if (c == '.' && saw) {
            if (oct == 4) return 0;
            *++p = 0;
            saw = 0;
        } else return 0;
    }
    if (oct < 4) return 0;
    *out = *(unsigned *)ip;
    return 1;
}
