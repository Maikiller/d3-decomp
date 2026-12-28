extern "C" void sub_1406fc190(void *, const char *, int, int *, int, int, __int64, int, int);
extern "C" volatile __int64 g_141426d20;
extern "C" void *g_14120c158[];
struct B {
    void *vt;
    __forceinline B()
    {
        __int64 h = g_141426d20;
        int a[5];
        a[0] = 0x12; a[2] = 0x12; a[3] = 0x12; a[1] = 0x14; a[4] = 0x13;
        sub_1406fc190(this, "Vibrations", 0x44, a, 0, 0x88, h, 0x2005, 8);
    }
    ~B();
};
struct sub_140ebdf10 : B { sub_140ebdf10(); };
sub_140ebdf10::sub_140ebdf10() { vt = g_14120c158; }
