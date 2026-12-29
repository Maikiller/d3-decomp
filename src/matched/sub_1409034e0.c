typedef unsigned __int64 u64;
extern "C" void *sub_140175460(u64);
struct sub_14090e610 {
    char d[0xc0];
    sub_14090e610(void *);
    static void *operator new(u64 n) { return sub_140175460(n); }
};
struct Ptr {
    sub_14090e610 *p;
    Ptr(sub_14090e610 *x) : p(x) {}
    ~Ptr();
};
Ptr sub_1409034e0(void *arg) {
    return Ptr(new sub_14090e610(arg));
}
