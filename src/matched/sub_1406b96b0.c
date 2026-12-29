struct Ctx { void *a; void *b; };
extern "C" void *sub_14010e1b0(void *, Ctx *);
extern "C" void *sub_1401f7cd0(void *, Ctx *);
extern "C" void *sub_1402c08d0(void *, Ctx *);
extern "C" void sub_1406b9510(void *, void *, void *, void *, void *, void *);
extern "C" void sub_1406b96b0(char *p, void *first, void *second) {
    Ctx ctx = {second, first};
    sub_1406b9510(*(void **)p,
                  sub_14010e1b0(p + 0x40, &ctx),
                  sub_14010e1b0(p + 0x38, &ctx),
                  sub_1402c08d0(p + 0x30, &ctx),
                  sub_1401f7cd0(p + 0x28, &ctx),
                  sub_14010e1b0(p + 0x8, &ctx));
}
