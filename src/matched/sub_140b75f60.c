typedef unsigned long long u64;
extern void rev(char *s, char *e);
u64 f(u64 v, char *out) {
    char *p = out;
    if (!v) { *out = '0'; return 1; }
    do {
        *p++ = (char)(v % 10) + '0';
        v /= 10;
    } while (v);
    rev(out, p);
    return p - out;
}
