typedef unsigned __int64 u64;
extern "C" void *sub_140175460(u64);
struct sub_140e29260 {
    char d[0xb0];
    sub_140e29260(void *);
    static void *operator new(u64 n) { return sub_140175460(n); }
};
struct Ptr {
    sub_140e29260 *p;
    Ptr(sub_140e29260 *x) : p(x) {}
    ~Ptr();
};
Ptr sub_1406c5070(void *arg) {
    return Ptr(new sub_140e29260(arg));
}
