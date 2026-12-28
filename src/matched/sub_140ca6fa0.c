extern int strncmp(const char *a, const char *b, unsigned long long n);
const char *f(const char *h, const char *nd) {
    const char *e = nd, *q = h;
    int nl, hl;
    while (*e) e++;
    nl = (int)(e - nd);
    if (!nl) return h;
    while (*q) q++;
    hl = (int)(q - h);
    while (hl >= nl) {
        hl--;
        if (!strncmp(h, nd, nl)) return h;
        h++;
    }
    return 0;
}
