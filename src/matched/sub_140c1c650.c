extern int core(unsigned char c, const unsigned char *p, const unsigned char **end, unsigned base, char neg, char a, char *ovf);
int f(const unsigned char *s, const unsigned char **end, int base, char *povf) {
    unsigned char c, sign; char neg; char ovf;
    do { c = *s++; } while (c == ' ' || (unsigned char)(c - 9) <= 4);
    sign = c;
    neg = c == '-';
    if (((c - '+') & 0xfd) == 0) c = *s++;
    if (base == 0) {
        if (c != '0') base = 10;
        else if (((*s - 'X') & 0xdf) != 0) base = 8;
        else { base = 16; c = s[1]; s += 2; }
    } else if (base == 16 && c == '0' && ((*s - 'X') & 0xdf) == 0) {
        c = s[1]; s += 2;
    }
    ovf = 0;
    {
        int r = core(c, s, end, base, neg, ovf, &ovf);
        if (povf) *povf = ovf;
        if (sign == '-' && !ovf) r = -r;
        return r;
    }
}
