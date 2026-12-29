extern "C" void *sub_140175460(unsigned __int64);
extern "C" void sub_140175470(void *, unsigned __int64);
struct sub_140ac6a70 {
    char data[0x118];
    sub_140ac6a70();
    static void *operator new(size_t n) { return sub_140175460(n); }
    static void operator delete(void *p, size_t n) { sub_140175470(p, n); }
};
extern "C" sub_140ac6a70 *sub_140ac8180(void *) { return new sub_140ac6a70; }
