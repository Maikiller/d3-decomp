extern "C" void sub_1406fc190(void *, const char *, int, int *, int, int, __int64, int, int);
extern "C" volatile __int64 g_141405140;
extern "C" void *g_1410cfc40[];
struct B {
    void *vt;
    __forceinline B()
    {
        __int64 h = g_141405140;
        int a[5];
        a[0] = 0xf; a[2] = 0xf; a[3] = 0xf; a[1] = 0x11; a[4] = 0x10;
        sub_1406fc190(this, "Accolade", 0x42, a, 0, 0x10, h, 0x4005, 12);
    }
    ~B();
};
struct sub_1408890f0 : B { sub_1408890f0(); };
sub_1408890f0::sub_1408890f0() { vt = g_1410cfc40; }
