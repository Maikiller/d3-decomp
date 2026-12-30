extern "C" void *sub_140175460(unsigned __int64);
struct Slot {
    void *ptr;
    Slot() : ptr(0) {}
    void operator delete(void *);
    void *operator new(size_t size) noexcept { return sub_140175460(size); }
};
extern Slot *g_1416c5f18;
void sub_14048c770() {
    g_1416c5f18 = new Slot();
}
