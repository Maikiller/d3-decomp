typedef unsigned long long u64;
extern const char g_lo[], g_up[];
u64 f(char *d, u64 dn, const unsigned char *s, u64 n, int up) {
    u64 ret = n * 2;
    const unsigned char *s0 = s;
    char *end;
    if (d && dn) {
        end = d + dn - 1;
        if (d < end) {
            do {
                const char *t;
                if ((u64)(s - s0) >= n) break;
                t = up == 1 ? g_up : g_lo;
                *d++ = t[*s >> 4];
                if (d == end) break;
                *d++ = t[*s++ & 15];
            } while (d < end);
        }
        *d = 0;
    }
    return ret;
}
