struct K { void *x; void *y; };
extern "C" __declspec(noalias) void *sub_1401f7cd0(void *, const K &);
extern "C" __declspec(noalias) void *sub_1402c08d0(void *, const K &);
extern "C" void sub_140430cf0(void *, void *, void *);
extern "C" void sub_14056a630(char *o, void *a, void *b) {
    K k = { b, a };
    sub_140430cf0(o, sub_1402c08d0(o + 0x9, k), sub_1401f7cd0(o + 0x8, k));
}
