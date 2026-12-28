typedef unsigned short u16;
int f(const u16 *s, int n, int *used) {
    const u16 *p = s, *end; int len = 0; unsigned c;
    if (!n || !s) { if (used) *used = 0; return -1; }
    end = n < 0 ? (const u16 *)-1 : s + n;
    while (p < end) {
        c = *p++;
        if (c - 0xd800 <= 0x3ff && p < end && (unsigned)(*p - 0xdc00) <= 0x3ff)
            c = (c << 10) + *p++ - 0x35fdc00;
        if (c < 0x80) { len++; if (!c) goto done; }
        else if (c < 0x800) len += 2;
        else if (c < 0x10000) len += 3;
        else if (c < 0x200000) len += 4;
        else if (c < 0x4000000) len += 5;
        else if (c <= 0x7fffffff) len += 6;
        else len += 2;
    }
    len = -1;
done:
    if (used) *used = (int)(p - s);
    return len;
}
