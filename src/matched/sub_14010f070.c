typedef unsigned long long u64;
extern u64 slen(const char *s);
extern char cmp(const char *a, const char *b, u64 n);
const char *f(const char *h, const char *nd, u64 n) {
    u64 nl = slen(nd), hl = slen(h);
    if (hl < n) n = hl;
    n = (u64)(h + (n - nl));
    h--;
    if ((const char *)n > h) {
        do {
            if (cmp((const char *)n, nd, nl)) return (const char *)n;
        } while ((const char *)--n != h);
    }
    return 0;
}
