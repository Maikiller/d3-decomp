typedef unsigned __int64 u64;
extern "C" void *sub_140175460(u64);
struct sub_140e2ab80 {
    char d[0x30];
    sub_140e2ab80(void *);
    static void *operator new(u64 n) { return sub_140175460(n); }
};
struct Ptr {
    sub_140e2ab80 *p;
    Ptr(sub_140e2ab80 *x) : p(x) {}
    ~Ptr();
};
Ptr sub_1406c5150(void *arg) {
    return Ptr(new sub_140e2ab80(arg));
}
