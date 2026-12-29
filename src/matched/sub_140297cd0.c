extern "C" int sub_1402985c0(void *);
extern "C" void *sub_1402980f0(void *, int);
extern "C" void sub_1402078e0(void *, void *, void *), sub_1402984f0(void *, void *);
extern "C" void *sub_140297cd0(void *self, void *a, void *b, int k) {
    if (!sub_1402985c0(self)) return 0;
    void *o = sub_1402980f0(self, k);
    sub_1402078e0(o, a, b);
    sub_1402984f0(self, o);
    return o;
}
