extern "C" void sub_1406fc190(void *, const char *, int, int *, int, int, __int64, int, int);
extern "C" volatile __int64 g_141402a60;
extern "C" void *g_1410c4348[];
struct B {
    void *vt;
    __forceinline B()
    {
        __int64 h = g_141402a60;
        int a[5];
        a[0] = 0x12; a[2] = 0x12; a[3] = 0x12; a[1] = 0x14; a[4] = 0x13;
        sub_1406fc190(this, "SceneGroup", 0x22, a, 0, 0x28, h, 0x4005, 12);
    }
    ~B();
};
struct sub_14083d490 : B { sub_14083d490(); };
sub_14083d490::sub_14083d490() { vt = g_1410c4348; }
