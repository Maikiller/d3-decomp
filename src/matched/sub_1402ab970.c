extern "C" void *sub_140175460(unsigned __int64);
extern "C" void sub_1402aaeb0(void *);
extern void *g_14166eef8;

struct Object {
    char data[0x140];
    Object() { sub_1402aaeb0(this); }
    static void *operator new(unsigned __int64 size) throw() { return sub_140175460(size); }
    static void operator delete(void *) { __assume(0); }
};

void sub_1402ab970(void) {
    g_14166eef8 = new Object;
}
