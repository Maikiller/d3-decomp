typedef unsigned __int64 u64;
extern "C" void *sub_140175460(u64);
struct sub_1409f2480 {
    char d[0xf8];
    sub_1409f2480(void *);
    static void *operator new(u64 n) { return sub_140175460(n); }
};
struct Ptr {
    sub_1409f2480 *p;
    Ptr(sub_1409f2480 *x) : p(x) {}
    ~Ptr();
};
Ptr sub_1409f22d0(void *arg) {
    return Ptr(new sub_1409f2480(arg));
}
