struct VTable { void (*manage)(void *, const void *, int); };
struct Function {
    void *invoke;
    VTable *table;
    char storage[0x10];
    Function(const Function &o) {
        void (*fn)(void *, const void *, int) = o.table->manage;
        fn(storage, o.storage, 1);
        invoke = o.invoke;
        table = o.table;
    }
    ~Function();
};
extern "C" void *g_14120dd08[], *g_141219758[];
struct B0 { void *volatile vt; __forceinline B0() { vt = g_14120dd08; } };
struct B1 : B0 { __forceinline B1() { vt = g_141219758; } };
struct sub_140f23230 : B1 {
    int a, b;
    Function f;
    sub_140f23230(int x, int y, const Function &o);
};
sub_140f23230::sub_140f23230(int x, int y, const Function &o) : a(x), b(y), f(o) {}
