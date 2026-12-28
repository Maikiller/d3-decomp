extern "C" void sub_1406fc190(void *, const char *, int, int *, int, int, __int64, int, int);
extern "C" volatile __int64 g_1414049d0;
extern "C" void *g_1410cf850[];
struct B {
    void *vt;
    __forceinline B()
    {
        __int64 h = g_1414049d0;
        int a[5];
        a[0] = 0x1e; a[2] = 0x1e; a[3] = 0x1e; a[1] = 0x20; a[4] = 0x1f;
        sub_1406fc190(this, "AnimTree", 0x43, a, 0, 0x60, h, 0x4005, 76);
    }
    ~B();
};
struct sub_140888290 : B { sub_140888290(); };
sub_140888290::sub_140888290() { vt = g_1410cf850; }
