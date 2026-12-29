extern "C" void *sub_14010e1b0(void *, void *);
extern "C" void *sub_1401f7cd0(void *, void *);
extern "C" void *sub_1402c08d0(void *, void *);
extern "C" void sub_1406abfa0(void *, void *, void *, void *, void *);
extern "C" void sub_1406abb70(char *self, int a, void *b) {
    struct { void *b; int *a; } s = { b, &a };
    void *x = sub_1401f7cd0(self + 0x8, &s);
    void *y = sub_1402c08d0(self + 0x9, &s);
    void *z = sub_14010e1b0(self + 0x10, &s);
    sub_1406abfa0(self, sub_14010e1b0(self + 0x18, &s), z, y, x);
}
