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
bool f(const char *s) {
    u64 i = 0;
    while (s[i]) i++;
    if (i < 20) return 0;
    for (i = 0; s[i]; i++)
        if (!fc(g_dig, s[i])) break;
    if (i != 16) return 0;
    return ic(s + i, g_suf) == 0;
}
