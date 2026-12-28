typedef unsigned long long u64;
extern const char g_dig[], g_suf[];
static __forceinline const char *fc(const char *s, char c) {
    while (*s) { if (*s == c) return s; s++; }
    return c ? 0 : s;
}
static __forceinline int lo(int c) { return (unsigned)(c - 'A') <= 25 ? c + 32 : c; }
static __forceinline int ic(const char *a, const char *b) {
    int x, y;
    do { x = lo(*a++); y = lo(*b++); } while (x == y && x);
    return x - y;
}
bool f(const char *s, bool *flag) {
    u64 i, k;
    for (i = 0; s[i]; i++)
        if (!fc(g_dig, s[i])) break;
    if (i != 10 || s[10] != '.') return 0;
    k = 11;
    if (s[11] == '_') { *flag = 1; k = 12; }
    return ic(s + k, g_suf) == 0;
}
