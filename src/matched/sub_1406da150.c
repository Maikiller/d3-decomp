extern "C" void *sub_1401f7cd0(void *, void *);
extern "C" void *sub_1402c08d0(void *, void *);
extern "C" void *sub_14010e1b0(void *, void *);
extern "C" void sub_1406da080(void *, void *, void *, void *, void *, void *);
struct K { void *x; void *y; };
extern "C" void sub_1406da150(char *o, void *a, void *b) {
    K k = { b, a };
    void *r1 = sub_1401f7cd0(o + 0x8, &k);
    void *r2 = sub_1402c08d0(o + 0x9, &k);
    void *r3 = sub_14010e1b0(o + 0xc, &k);
    void *r4 = sub_14010e1b0(o + 0x10, &k);
    sub_1406da080(*(void **)o, sub_14010e1b0(o + 0x20, &k), r4, r3, r2, r1);
}
