extern "C" void sub_1406fc190(void *, const char *, int, int *, int, int, __int64, int, int);
extern "C" volatile __int64 g_1413f7d90;
extern "C" void *g_14106c300[];
struct B {
    void *vt;
    __forceinline B()
    {
        __int64 h = g_1413f7d90;
        int a[5];
        a[0] = 0x14; a[2] = 0x14; a[3] = 0x14; a[1] = 0x16; a[4] = 0x15;
        sub_1406fc190(this, "Shakes", 0x26, a, 0, 0x1a0, h, 0x2241, 16394);
    }
    ~B();
};
struct sub_1405d74a0 : B { sub_1405d74a0(); };
sub_1405d74a0::sub_1405d74a0() { vt = g_14106c300; }
