typedef unsigned u32;
extern const char d2[];
#define P2(i) { *p++ = d2[(i)*2]; *p++ = d2[(i)*2+1]; }
char *f(u32 v, char *p) {
    u32 q;
    if (v >= 1000000000) { q = v / 100000000; P2(q); v -= q * 100000000; goto l8; }
    if (v < 100) { if (v >= 10) goto l2; *p++ = (char)v + '0'; *p = 0; return p; }
    if (v < 10000) { if (v >= 1000) goto l4; q = v / 100; *p++ = (char)q + '0'; goto a2; }
    if (v < 1000000) { if (v >= 100000) goto l6; q = v / 10000; *p++ = (char)q + '0'; goto a4; }
    if (v < 100000000) { if (v >= 10000000) goto l8; q = v / 1000000; *p++ = (char)q + '0'; goto a6; }
    q = v / 100000000; *p = (char)q + '0'; v -= q * 100000000; p += 1;
l8: q = v / 1000000; P2(q);
a6: v -= q * 1000000;
l6: q = v / 10000; P2(q);
a4: v -= q * 10000;
l4: q = v / 100; P2(q);
a2: v -= q * 100;
l2: p[0] = d2[(int)v * 2]; p[1] = d2[(int)v * 2 + 1]; p[2] = 0;
    return p + 2;
}
