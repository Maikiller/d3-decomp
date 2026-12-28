extern "C" void sub_1406fc190(void *, const char *, int, int *, int, int, __int64, int, int);
extern "C" volatile __int64 g_14140ab80;
extern "C" void *g_1410e06c0[];
struct B {
    void *vt;
    __forceinline B()
    {
        __int64 h = g_14140ab80;
        int a[5];
        a[0] = 0x12; a[2] = 0x12; a[3] = 0x12; a[1] = 0x14; a[4] = 0x13;
        sub_1406fc190(this, "TimedEvent", 0x37, a, 0, 0x10, h, 0x9005, 4);
    }
    ~B();
};
struct sub_1408cbfa0 : B { sub_1408cbfa0(); };
sub_1408cbfa0::sub_1408cbfa0() { vt = g_1410e06c0; }
