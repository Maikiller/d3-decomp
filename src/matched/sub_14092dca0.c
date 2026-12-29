typedef unsigned __int64 u64;
extern "C" void *sub_140175460(u64);
extern "C" char g_141126650, g_1411266f8;
struct Base {
    void *volatile table;
    Base() { table = &g_141126650; }
};
struct Derived : Base {
    Derived() { table = &g_1411266f8; }
    static void *operator new(u64 n) { return sub_140175460(n); }
};
struct Ptr {
    Derived *p;
    Ptr(Derived *x) : p(x) {}
    ~Ptr();
};
Ptr sub_14092dca0() {
    return Ptr(new Derived);
}
