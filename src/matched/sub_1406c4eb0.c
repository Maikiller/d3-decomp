typedef unsigned __int64 u64;
extern "C" void *sub_140175460(u64);
struct sub_140df2700 {
    char d[0x108];
    sub_140df2700(void *);
    static void *operator new(u64 n) { return sub_140175460(n); }
};
struct Ptr {
    sub_140df2700 *p;
    Ptr(sub_140df2700 *x) : p(x) {}
    ~Ptr();
};
Ptr sub_1406c4eb0(void *arg) {
    return Ptr(new sub_140df2700(arg));
}
