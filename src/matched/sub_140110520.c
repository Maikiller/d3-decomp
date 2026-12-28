char *f(const char *s, char *d, int n) {
    char *p = d;
    if (d && n > 0) {
        if (!s) { *d = 0; return d; }
        do {
            char c = *s++;
            n--;
            if (!c) { *p = 0; return d; }
            *p = c == '/' ? '\\' : c;
            p++;
        } while (n);
        p[-1] = 0;
    }
    return d;
}
