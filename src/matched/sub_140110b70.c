typedef unsigned long long u64;
extern const char *fsep(const char *s);
extern void cpy(char *d, const char *s, u64 n);
void f(const char *path, char *dir, int dn, char *name, int nn) {
    const char *b;
    int n;
    if (!path) {
        if (dir && dn > 0) *dir = 0;
        if (name && nn > 0) *name = 0;
        return;
    }
    b = fsep(path);
    if (dir) {
        n = (int)b - (int)path + 1;
        cpy(dir, path, dn < n ? dn : n);
    }
    if (name) cpy(name, b, nn);
}
