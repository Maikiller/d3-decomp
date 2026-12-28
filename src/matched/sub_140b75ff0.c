typedef unsigned long long u64;
extern void rev(char *s, char *e);
extern const char g_hex[];
u64 f(u64 v, char *out) {
    char *p = out;
    if (!v) { *out = '0'; return 1; }
    do {
        *p++ = g_hex[v & 0xf];
        v >>= 4;
    } while (v);
    rev(out, p);
    return p - out;
}
