struct K { void *x; void *y; };
extern "C" __declspec(noalias) void *sub_1401f7cd0(void *, const K &);
extern "C" __declspec(noalias) void *sub_1402c08d0(void *, const K &);
extern "C" void sub_1401f7e40(void *, void *, void *);
extern "C" void sub_140430d00(char *o, void *a, void *b) {
    K k = { b, a };
    sub_1401f7e40(o, sub_1402c08d0(o + 0x9, k), sub_1401f7cd0(o + 0x8, k));
}
