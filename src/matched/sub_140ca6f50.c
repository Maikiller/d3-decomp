char *f(char *s, int c) {
    char *e = s, *p; int n;
    while (*e) e++;
    n = (int)(e - s);
    p = s - 1 + n;
    if (n) do { n--; if (*p == c) return p; p--; } while (n);
    return 0;
}
