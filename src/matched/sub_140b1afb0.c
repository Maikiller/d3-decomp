static char hexn(const char *s, unsigned n, unsigned *out);
extern unsigned surr(unsigned hi, unsigned lo);
const char *f(const char *s, unsigned *out) {
    const char *p = s + 1;
    unsigned n = *s == 'u' ? 4 : (*s == 'U' ? 8 : 0);
    unsigned lo;
    if (!hexn(p, n, out)) return s;
    p += n;
    if (*out - 0xd800 <= 0x3ff && p[0] == '\\' && p[1] == 'u' && hexn(p + 2, 4, &lo) && lo - 0xdc00 <= 0x3ff) {
        *out = surr(*out, lo);
        p += 6;
    }
    return p;
}
#pragma code_seg(".text$zz")
__declspec(noinline) static char hexn(const char *s, unsigned n, unsigned *out) {
    const char *e;
    *out = 0;
    if (n) {
        for (e = s + (int)n; s < e; s++) {
            int c = *s, d;
            if (!c) return 0;
            if ((unsigned char)(c - '0') <= 9) d = c - '0';
            else if ((unsigned char)(c - 'a') <= 25) d = c - 'W';
            else d = (unsigned char)(c - 'A') <= 25 ? c - '7' : -1;
            *out = (*out << 4) + d;
        }
        return 1;
    }
    return 0;
}
