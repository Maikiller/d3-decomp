extern char g_141125570;
void *sub_140175bf0(size_t, char *, int);
void *sub_140c74392(void *, int, size_t);
void *sub_14091c3a0(void *ctx, unsigned a, unsigned b) {
    unsigned size = a * b;
    void *p = sub_140175bf0(size, &g_141125570, 0x2e);
    if (p) return sub_140c74392(p, 0, size);
    return p;
}
