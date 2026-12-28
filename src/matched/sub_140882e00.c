extern "C" void sub_1406fc190(void *, const char *, int, int *, int, int, __int64, int, int);
extern "C" volatile __int64 g_1414045c0;
extern "C" void *g_1410ce668[];
struct B {
    void *vt;
    __forceinline B()
    {
        __int64 h = g_1414045c0;
        int a[5];
        a[0] = 0x1a; a[2] = 0x1a; a[3] = 0x1a; a[1] = 0x1c; a[4] = 0x1b;
        sub_1406fc190(this, "BossEncounter", 0x40, a, 0, 0x74, h, 0x8005, 12);
    }
    ~B();
};
struct sub_140882e00 : B { sub_140882e00(); };
sub_140882e00::sub_140882e00() { vt = g_1410ce668; }
