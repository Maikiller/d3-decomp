struct K { void *x; void *y; };
extern "C" __declspec(noalias) void *sub_1401f7cd0(void *, const K &);
extern "C" __declspec(noalias) void *sub_14010e1b0(void *, const K &);
extern "C" void sub_1401f7e50(void *, void *, void *);
extern "C" void sub_1401f7eb0(char *o, void *a, void *b) {
    K k = { b, a };
    sub_1401f7e50(o, sub_14010e1b0(o + 0x10, k), sub_1401f7cd0(o + 0x8, k));
}
