typedef struct { const char *p; const char *delim; } T;
extern int isdel(int c, const char *set);
int f(T *t, char *out, unsigned n) {
    const char *p = t->p;
    unsigned i;
    if (!*p) return 0;
    for (i = 0; *p; p = t->p) {
        if (isdel(*p, t->delim)) {
            t->p = ++p;
            if (i) break;
        } else {
            if (i < n - 1) { *out++ = *p; i++; }
            t->p++;
        }
    }
    *out = 0;
    return i != 0;
}
