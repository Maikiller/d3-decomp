extern "C" void sub_1406fc190(void *, const char *, int, int *, int, int, __int64, int, int);
extern "C" volatile __int64 g_1413f7e10;
extern "C" void *g_14106c7a0[];
struct B {
    void *vt;
    __forceinline B()
    {
        __int64 h = g_1413f7e10;
        int a[5];
        a[0] = 0x11; a[2] = 0x11; a[3] = 0x11; a[1] = 0x13; a[4] = 0x12;
        sub_1406fc190(this, "Anim2D", 0x7, a, 0, 0x40, h, 0x2005, 8);
    }
    ~B();
};
struct sub_1405d95d0 : B { sub_1405d95d0(); };
sub_1405d95d0::sub_1405d95d0() { vt = g_14106c7a0; }
