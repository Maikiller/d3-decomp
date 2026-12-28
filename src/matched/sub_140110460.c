typedef unsigned long long u64;
extern void cpyn(char *d, const char *s, u64 n);
extern void addsep(char *d, int n, char sep);
extern void cat(char *d, const char *s, u64 n);
extern void fix(const char *s, char *d, int n);
void f(char *out, int n, const char *a, const char *b) {
    if (out) {
        cpyn(out, a, n);
        if (*out) addsep(out, n, 0);
        if (b) while (*b == '/' || *b == '\\') b++;
        cat(out, b, n);
        fix(out, out, n);
    }
}
