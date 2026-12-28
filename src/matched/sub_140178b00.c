int f(char *dst, const char *p, const char *src) {
    int n = 0;
    if (*p) {
        const char *q = p;
        do {
            if (!src[q - p] || *q != src[q - p]) break;
            dst[q - p] = *q;
            q++;
            n++;
        } while (*q);
    }
    dst[n] = 0;
    return n;
}
