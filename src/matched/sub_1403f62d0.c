typedef unsigned __int64 u64;
extern "C" void *sub_140175460(u64);
extern "C" void sub_140175470(void *, u64);
inline void *operator new(u64, void *p) { return p; }
inline void operator delete(void *, void *) {}
struct Base { ~Base(); };
struct Item : Base { char data[0x250]; Item() {} void sub_1403f6250(); };
extern "C" Item *g_14167da38;
extern "C" void sub_1403f62d0(void) {
    void *m = sub_140175460(0x250);
    __assume(m != 0);
    g_14167da38 = new (m) Item;
    g_14167da38->sub_1403f6250();
}
