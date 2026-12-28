static __forceinline int ul(unsigned char c) {
    if (!(c & 0x80)) return 1;
    if ((c & 0xe0) == 0xc0) return 2;
    if ((c & 0xf0) == 0xe0) return 3;
    return (c & 0xf8) == 0xf0 ? 4 : 1;
}
char *f(char *d, const char *s, int n) {
    char *r = d;
    if (n > 0) {
        int k = ul(*s);
        while (k < n) {
            char c;
            n = n - 1; if (!n) break;
            c = *s; 
            if (!c) break;
            *d++ = c; s++;
            if (k > 1) k--;
            else k = ul(*s);
        }
        *d = 0;
    }
    return r;
}
