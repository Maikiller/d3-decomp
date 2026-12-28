char *f(const char *s, char *d, int n) {
    char *p = d, *last;
    if (!d || n <= 0) return 0;
    if (!s || n == 1) { *d = 0; return d; }
    for (;;) {
        char c = *s++;
        n--;
        last = p;
        if (!c) { *p = 0; return d; }
        if (c == '/' || c == '\\') {
            char other = c == '/' ? '\\' : '/';
            char *q = p + 1;
            *p = c;
            if (!q || n <= 0) break;
            if (s) {
                do {
                    char k = *s++;
                    n--;
                    last = q;
                    if (!k) goto term;
                    *q++ = k == other ? c : k;
                } while (n);
                *last = 0;
                return d;
            }
term:
            *q = 0;
            return d;
        }
        *p++ = c;
        if (!n) break;
    }
    *last = 0;
    return d;
}
