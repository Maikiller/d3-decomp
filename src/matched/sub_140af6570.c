extern "C" void *sub_140175460(size_t);
struct sub_140af5f10 {
    char data[0x50];
    sub_140af5f10();
    void *operator new(size_t n) { return sub_140175460(n); }
    void operator delete(void *);
};
extern sub_140af5f10 *g_14180afd0;
extern "C" void sub_140af6a80();
extern "C" int sub_140ad16a0(void (*)());
int sub_140af6570() {
    g_14180afd0 = new sub_140af5f10;
    return sub_140ad16a0(sub_140af6a80);
}
