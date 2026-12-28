typedef bool (*Callback)(void *, unsigned *, void *);
bool f(void *a, void *b, void *c, int d, unsigned n) {
    unsigned expected = n;
    if (((Callback *)a)[11](c, &n, b) && n == expected) return true;
    return false;
}
