extern "C" void *sub_14010e1b0(void *, void *);
extern "C" void *sub_1401f7cd0(void *, void *);
extern "C" void *sub_1402c08d0(void *, void *);
extern "C" void sub_14053df00(void *, void *, void *, void *, void *);
extern "C" void sub_14053d870(char *self, int a, void *b) {
    struct { void *b; int *a; } s = { b, &a };
    void *x = sub_1401f7cd0(self + 0x20, &s);
    void *y = sub_1402c08d0(self + 0x21, &s);
    void *z = sub_14010e1b0(self + 0x28, &s);
    sub_14053df00(self, sub_14010e1b0(self + 0x40, &s), z, y, x);
}
