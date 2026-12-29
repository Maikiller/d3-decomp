typedef unsigned __int64 u64;
extern "C" void *sub_140175460(u64);
struct sub_140e27e50 {
    char d[0x68];
    sub_140e27e50(void *);
    static void *operator new(u64 n) { return sub_140175460(n); }
};
struct Ptr {
    sub_140e27e50 *p;
    Ptr(sub_140e27e50 *x) : p(x) {}
    ~Ptr();
};
Ptr sub_1406c5370(void *arg) {
    return Ptr(new sub_140e27e50(arg));
}
