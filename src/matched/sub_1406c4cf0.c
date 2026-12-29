typedef unsigned __int64 u64;
extern "C" void *sub_140175460(u64);
struct sub_140e1bfe0 {
    char d[0x278];
    sub_140e1bfe0(void *);
    static void *operator new(u64 n) { return sub_140175460(n); }
};
struct Ptr {
    sub_140e1bfe0 *p;
    Ptr(sub_140e1bfe0 *x) : p(x) {}
    ~Ptr();
};
Ptr sub_1406c4cf0(void *arg) {
    return Ptr(new sub_140e1bfe0(arg));
}
