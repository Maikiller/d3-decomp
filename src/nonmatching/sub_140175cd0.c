typedef unsigned long long u64;
u64 f(const char *hay, u64 hlen, const char *needle, u64 pos, u64 n) {
    u64 i, end, k;
    if (pos <= hlen) {
        if (!n) return pos;
        for (i = pos, end = pos + n; end <= hlen; i++, end++) {
            for (k = 0; ; k++) {
                if (k >= n) return i;
                if (hay[end - n + k] != needle[k]) break;
            }
        }
    }
    return (u64)-1;
}
