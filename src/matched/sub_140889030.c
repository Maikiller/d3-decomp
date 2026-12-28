extern "C" void sub_1406fc190(void *, const char *, int, int *, int, int, __int64, int, int);
extern "C" volatile __int64 g_1414050d0;
extern "C" void *g_1410cfb38[];
struct B {
    void *vt;
    __forceinline B()
    {
        __int64 h = g_1414050d0;
        int a[5];
        a[0] = 0x11; a[2] = 0x11; a[3] = 0x11; a[1] = 0x13; a[4] = 0x12;
        sub_1406fc190(this, "Lore", 0x3b, a, 0, 0x24, h, 0x4005, 12);
    }
    ~B();
};
struct sub_140889030 : B { sub_140889030(); };
sub_140889030::sub_140889030() { vt = g_1410cfb38; }
