extern "C" void sub_1406fc190(void *, const char *, int, int *, int, int, __int64, int, int);
extern "C" volatile __int64 g_14140a5c0;
extern "C" void *g_1410e0478[];
struct B {
    void *vt;
    __forceinline B()
    {
        __int64 h = g_14140a5c0;
        int a[5];
        a[0] = 0x2d; a[2] = 0x2d; a[3] = 0x2d; a[1] = 0x2f; a[4] = 0x2e;
        sub_1406fc190(this, "Condition", 0x33, a, 0, 0x4d8, h, 0x8241, 16398);
    }
    ~B();
};
struct sub_1408cb2c0 : B { sub_1408cb2c0(); };
sub_1408cb2c0::sub_1408cb2c0() { vt = g_1410e0478; }
