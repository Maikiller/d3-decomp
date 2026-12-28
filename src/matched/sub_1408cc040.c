extern "C" void sub_1406fc190(void *, const char *, int, int *, int, int, __int64, int, int);
extern "C" volatile __int64 g_14140abf0;
extern "C" void *g_1410e07b8[];
struct B {
    void *vt;
    __forceinline B()
    {
        __int64 h = g_14140abf0;
        int a[5];
        a[0] = 0x19; a[2] = 0x19; a[3] = 0x19; a[1] = 0x1b; a[4] = 0x1a;
        sub_1406fc190(this, "Adventure", 0x2, a, 0, 0x24, h, 0x8005, 12);
    }
    ~B();
};
struct sub_1408cc040 : B { sub_1408cc040(); };
sub_1408cc040::sub_1408cc040() { vt = g_1410e07b8; }
