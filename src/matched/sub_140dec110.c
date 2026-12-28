struct Ctx { void *c; void *b; void *a; };
extern "C" void *sub_1401f7cd0(char *, Ctx *);
extern "C" void *sub_1402c08d0(char *, Ctx *);
extern "C" void *sub_140569da0(char *, Ctx *);
extern "C" void *sub_14010e1b0(char *, Ctx *);
extern "C" void sub_140debb10(void *, void *, void *, void *, void *);
extern "C" void sub_140dec110(char *self, void *a, void *b, void *c)
{
    Ctx x = { c, b, a };
    sub_140debb10(*(void **)self,
                  sub_14010e1b0(self + 0x10, &x),
                  sub_140569da0(self + 0xa, &x),
                  sub_1402c08d0(self + 0x9, &x),
                  sub_1401f7cd0(self + 0x8, &x));
}
