typedef unsigned __int64 u64;
extern "C" void *sub_140175460(u64);
struct sub_140e25680 {
    char d[0x48];
    sub_140e25680(void *);
    static void *operator new(u64 n) { return sub_140175460(n); }
};
struct Ptr {
    sub_140e25680 *p;
    Ptr(sub_140e25680 *x) : p(x) {}
    ~Ptr();
};
Ptr sub_1406c51c0(void *arg) {
    return Ptr(new sub_140e25680(arg));
}
