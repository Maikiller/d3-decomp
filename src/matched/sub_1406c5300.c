typedef unsigned __int64 u64;
extern "C" void *sub_140175460(u64);
struct sub_140dfc330 {
    char d[0x660];
    sub_140dfc330(void *);
    static void *operator new(u64 n) { return sub_140175460(n); }
};
struct Ptr {
    sub_140dfc330 *p;
    Ptr(sub_140dfc330 *x) : p(x) {}
    ~Ptr();
};
Ptr sub_1406c5300(void *arg) {
    return Ptr(new sub_140dfc330(arg));
}
