typedef char (*Callback)(void *, void *, int, unsigned);
bool f(void **a) {
    unsigned count = *(unsigned *)(a + 8);
    if (count <= 1) return true;
    return ((Callback *)*a)[13](a, a[5], 0, count * 4 + 8) != 0;
}
