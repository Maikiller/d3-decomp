extern "C" void *sub_140175460(size_t);
struct Index {
    int value;
    Index() : value(-1) {}
    void *operator new(size_t n) { return sub_140175460(n); }
    void operator delete(void *);
};
extern Index *g_1416c5c90;
void sub_140461510() {
    g_1416c5c90 = new Index;
}
