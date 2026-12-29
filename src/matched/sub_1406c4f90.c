typedef unsigned __int64 u64;
extern "C" void *sub_140175460(u64);
struct sub_140de7950 {
    char d[0x138];
    sub_140de7950(void *);
    static void *operator new(u64 n) { return sub_140175460(n); }
};
struct Ptr {
    sub_140de7950 *p;
    Ptr(sub_140de7950 *x) : p(x) {}
    ~Ptr();
};
Ptr sub_1406c4f90(void *arg) {
    return Ptr(new sub_140de7950(arg));
}
