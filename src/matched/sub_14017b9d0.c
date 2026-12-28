extern "C" void *sub_140175460(unsigned __int64);
struct sub_140179450 {
    char data[0x68];
    sub_140179450();
    void *operator new(unsigned __int64 n) { return sub_140175460(n); }
    void operator delete(void *);
};
extern "C" sub_140179450 *g_14146dd40;
extern "C" sub_140179450 *sub_14017b9d0() {
    if (!g_14146dd40) g_14146dd40 = new sub_140179450;
    return g_14146dd40;
}
