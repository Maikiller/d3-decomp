extern "C" void *sub_140175460(size_t);
struct sub_140563a30 {
    char data[0xe0];
    sub_140563a30();
    void *operator new(size_t n) { return sub_140175460(n); }
    void operator delete(void *);
};
extern "C" sub_140563a30 *g_1416c9488;
void sub_140563d30() {
    g_1416c9488 = new sub_140563a30;
}
