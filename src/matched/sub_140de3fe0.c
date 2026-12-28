extern void *sub_14010e1b0(void *, void *);
extern void *sub_1401f7cd0(void *, void *);
extern void *sub_1402c08d0(void *, void *);
extern void sub_1405df8c0(void *, void *, void *, void *, void *);
void sub_140de3fe0(char *self, void *a, void *b) {
    struct { void *b; void *a; } s;
    void *x, *y, *z, *w;
    s.a = a;
    s.b = b;
    x = sub_14010e1b0(self + 0x8, &s);
    y = sub_1401f7cd0(self + 0x28, &s);
    z = sub_1402c08d0(self + 0x30, &s);
    sub_1405df8c0(*(void **)self, sub_14010e1b0(self + 0x38, &s), z, y, x);
}
