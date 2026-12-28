typedef unsigned long long u64;
extern char ulen(const char *s, u64 n, u64 *out);
extern void cpyn(char *d, const char *s, u64 n);
extern u64 chl(const char *s);
char *f(const char *s, char *d, u64 cap, u64 max) {
    u64 len = 0, n, keep, tail, i, k, w, m;
    char *r = d;
    if (!d || !s || !cap || max < 3 || cap < max) return 0;
    n = (u64)-1;
    do n++; while (s[n]);
    if (!ulen(s, n, &len)) return 0;
    if (len <= max) { cpyn(d, s, cap); return d; }
    w = max - 3;
    keep = w >> 1;
    tail = (w & 1) ? len - keep - 1 : len - keep;
    for (i = 0; i < keep; i++)
        for (k = chl(s); k; k--) *d++ = *s++;
    *(unsigned short *)d = 0x2e2e;
    d[2] = '.';
    d += 3;
    for (i = keep; i < tail; i++) {
        m = chl(s);
        if (m) s += m;
    }
    if (i < len)
        for (m = len - i; m; m--)
            for (k = chl(s); k; k--) *d++ = *s++;
    *d = 0;
    return r;
}
