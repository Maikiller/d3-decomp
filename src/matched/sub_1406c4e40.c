typedef unsigned __int64 u64;
extern "C" void *sub_140175460(u64);
struct sub_140dec490 {
    char d[0x1a8];
    sub_140dec490(void *);
    static void *operator new(u64 n) { return sub_140175460(n); }
};
struct Ptr {
    sub_140dec490 *p;
    Ptr(sub_140dec490 *x) : p(x) {}
    ~Ptr();
};
Ptr sub_1406c4e40(void *arg) {
    return Ptr(new sub_140dec490(arg));
}
