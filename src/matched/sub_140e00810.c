extern "C" void *sub_14010e1b0(void *, void *);
extern "C" void *sub_1401f7cd0(void *, void *);
extern "C" void sub_1405df8c0(void *, void *, void *, void *, void *);
extern "C" void sub_140e00810(char *self, void *a) {
    struct { void *a; } s = { a };
    void *x = sub_14010e1b0(self + 0x8, &s);
    void *y = sub_14010e1b0(self + 0x28, &s);
    void *z = sub_1401f7cd0(self + 0x48, &s);
    sub_1405df8c0(*(void **)self, sub_14010e1b0(self + 0x50, &s), z, y, x);
}
