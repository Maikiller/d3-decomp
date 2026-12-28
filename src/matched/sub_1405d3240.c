extern "C" void sub_1406fc190(void *, const char *, int, int *, int, int, __int64, int, int);
extern "C" volatile __int64 g_1413f7c40;
extern "C" void *g_14106be18[];
struct B {
    void *vt;
    __forceinline B()
    {
        __int64 h = g_1413f7c40;
        int a[5];
        a[0] = 0x33; a[2] = 0x33; a[3] = 0x33; a[1] = 0x35; a[4] = 0x34;
        sub_1406fc190(this, "Cloth", 0xb, a, 0, 0x64, h, 0x2005, 8);
    }
    ~B();
};
struct sub_1405d3240 : B { sub_1405d3240(); };
sub_1405d3240::sub_1405d3240() { vt = g_14106be18; }
