extern "C" void sub_1406fc190(void *, const char *, int, int *, int, int, __int64, int, int);
extern "C" volatile __int64 g_1413f7790;
extern "C" void *g_1410694d8[];
struct B {
    void *vt;
    __forceinline B()
    {
        __int64 h = g_1413f7790;
        int a[5];
        a[0] = 0x25; a[2] = 0x25; a[3] = 0x25; a[1] = 0x27; a[4] = 0x26;
        sub_1406fc190(this, "Physics", 0x1c, a, 0, 0x44, h, 0x2005, 8);
    }
    ~B();
};
struct sub_1405a1b90 : B { sub_1405a1b90(); };
sub_1405a1b90::sub_1405a1b90() { vt = g_1410694d8; }
