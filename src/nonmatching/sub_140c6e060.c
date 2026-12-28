typedef unsigned long long u64;
static u64 put(char *d, u64 n, unsigned v);
u64 f(char *out, u64 cap, const unsigned char *p, const unsigned char *end) {
    u64 r; unsigned v = *p++, a = v / 40, w;
    v -= a * 40;
    r = put(out, cap, a);
    if (r < cap) out[r] = '.';
    r++;
    r += put(r < cap ? out + r : 0, r < cap ? cap - r : 0, v);
    while (p < end) {
        if (r < cap) out[r] = '.';
        r++;
        w = 0;
        do {
            if (w & 0xff000000) return 0;
            v = *p++;
            w = (w << 7) | (v & 0x7f);
        } while (v & 0x80);
        r += put(r < cap ? out + r : 0, r < cap ? cap - r : 0, w);
    }
    if (r < cap) out[r] = 0;
    return r;
}
#pragma code_seg(".text$zz")
__declspec(noinline) static u64 put(char *d, u64 n, unsigned v) {
    u64 r = 0; unsigned q = v / 10;
    if (q) { r = put(d, n, q); v -= q * 10; }
    if (r < n) d[r] = (char)v + '0';
    r++;
    if (r < n) d[r] = 0;
    return r;
}
