extern "C" void sub_1406fc190(void *, const char *, int, int *, int, int, __int64, int, int);
extern "C" volatile __int64 g_14140a4f8;
extern "C" void *g_1410e0280[];
struct B {
    void *vt;
    __forceinline B()
    {
        __int64 h = g_14140a4f8;
        int a[5];
        a[0] = 0x13; a[2] = 0x13; a[3] = 0x13; a[1] = 0x15; a[4] = 0x14;
        sub_1406fc190(this, "FlagSet", 0x12, a, 0, 0x20, h, 0x5005, 12);
    }
    ~B();
};
struct sub_1408cb0e0 : B { sub_1408cb0e0(); };
sub_1408cb0e0::sub_1408cb0e0() { vt = g_1410e0280; }
