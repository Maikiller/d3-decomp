struct Ctx { void *x, *y; };
extern "C" void *sub_1401f7cd0(void *, Ctx *);
extern "C" void *sub_1402c08d0(void *, Ctx *);
extern "C" void *sub_14010e1b0(void *, Ctx *);
extern "C" void sub_1406098c0(void *, void *, void *, void *, void *, void *, void *);
extern "C" void sub_140609c40(char *self, void *a, void *b) {
    Ctx c;
    c.y = a;
    c.x = b;
    sub_1406098c0(*(void **)self,
                  sub_14010e1b0(self + 0x50, &c),
                  sub_14010e1b0(self + 0x48, &c),
                  sub_14010e1b0(self + 0x38, &c),
                  sub_14010e1b0(self + 0x10, &c),
                  sub_1402c08d0(self + 0x9, &c),
                  sub_1401f7cd0(self + 0x8, &c));
}
