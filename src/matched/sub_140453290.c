extern "C" void *sub_140175460(unsigned __int64);
struct Value {
    int v;
    Value() : v(-1) {}
    void *operator new(unsigned __int64 n) { return sub_140175460(n); }
    void operator delete(void *);
};
extern "C" Value *g_1416c5c58;
extern "C" void sub_140453290() { g_1416c5c58 = new Value; }
