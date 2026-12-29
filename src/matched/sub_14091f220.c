struct Range { void *cur; void *end; };
extern "C" void *sub_1401f7cd0(void *, Range *);
extern "C" void *sub_1402c08d0(void *, Range *);
extern "C" void *sub_14010e1b0(void *, Range *);
extern "C" void sub_14091f1f0(void *, void *, void *, void *, void *);
extern "C" void sub_14091f220(char *p, void *end, void *cur) {
    Range r;
    r.end = end;
    r.cur = cur;
    sub_14091f1f0(*(void **)p, sub_14010e1b0(p + 0x30, &r), sub_14010e1b0(p + 0x10, &r), sub_1402c08d0(p + 0x9, &r), sub_1401f7cd0(p + 0x8, &r));
}
