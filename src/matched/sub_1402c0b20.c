extern "C" void *sub_14010e1b0(void *, void *);
extern "C" void *sub_1401f7cd0(void *, void *);
extern "C" void *sub_1402c08d0(void *, void *);
extern "C" void sub_1402c0ee0(void *, void *, void *, void *, void *);
extern "C" void sub_1402c0b20(char *self, int a, void *b) {
    struct { void *b; int *a; } s = { b, &a };
    void *x = sub_1401f7cd0(self + 0x20, &s);
    void *y = sub_1402c08d0(self + 0x21, &s);
    void *z = sub_14010e1b0(self + 0x24, &s);
    sub_1402c0ee0(self, sub_14010e1b0(self + 0x28, &s), z, y, x);
}
