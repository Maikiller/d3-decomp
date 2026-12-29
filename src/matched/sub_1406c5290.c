typedef unsigned __int64 u64;
extern "C" void *sub_140175460(u64);
struct sub_140dfa330 {
    char d[0x78];
    sub_140dfa330(void *);
    static void *operator new(u64 n) { return sub_140175460(n); }
};
struct Ptr {
    sub_140dfa330 *p;
    Ptr(sub_140dfa330 *x) : p(x) {}
    ~Ptr();
};
Ptr sub_1406c5290(void *arg) {
    return Ptr(new sub_140dfa330(arg));
}
