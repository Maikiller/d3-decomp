typedef unsigned long long u64;
static int dig(unsigned char c);
u64 f(unsigned char c, const unsigned char *p, const unsigned char **end, unsigned base, char *ovf, u64 lim) {
    u64 cut = lim / base, r = 0;
    unsigned rem = (unsigned)(lim % base);
    unsigned d = dig(c);
    while (d < base) {
        if (r < cut || (r == cut && d <= rem)) r = r * base + d;
        else *ovf = 1;
        { unsigned char ch = *p; p++; d = dig(ch); }
    }
    if (!end) return r;
    *end = p - 1;
    return r;
}
#pragma code_seg(".text$zz")
__declspec(noinline) static int dig(unsigned char c) {
    if ((unsigned char)(c - '0') <= 9) return (char)c - '0';
    if ((unsigned char)(c - 'a') <= 25) return (char)c - 'W';
    if ((unsigned char)(c - 'A') <= 25) return (char)c - '7';
    return -1;
}
