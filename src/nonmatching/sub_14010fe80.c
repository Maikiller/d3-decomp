const char *f(const char *s, const char *set, int n) {
    const char *end, *q;
    if (s && set && *set && n >= 1) {
        for (end = s + n; *s && s < end; s++) {
            q = set;
            do { if (*s == *q) return s; } while (*++q);
        }
    }
    return 0;
}
