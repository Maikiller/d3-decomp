typedef unsigned __int64 u64;
extern "C" void *sub_140175460(u64);
struct sub_1409f24c0 {
    char d[0xa0];
    sub_1409f24c0(void *);
    static void *operator new(u64 n) { return sub_140175460(n); }
};
struct Ptr {
    sub_1409f24c0 *p;
    Ptr(sub_1409f24c0 *x) : p(x) {}
    ~Ptr();
};
Ptr sub_1409f2340(void *arg) {
    return Ptr(new sub_1409f24c0(arg));
}
