extern "C" void sub_1406fc190(void *, const char *, int, int *, int, int, __int64, int, int);
extern "C" volatile __int64 g_141402ba0;
extern "C" void *g_1410c4570[];
struct B {
    void *vt;
    __forceinline B()
    {
        __int64 h = g_141402ba0;
        int a[5];
        a[0] = 0x1a; a[2] = 0x1a; a[3] = 0x1a; a[1] = 0x1c; a[4] = 0x1b;
        sub_1406fc190(this, "SkillKit", 0x27, a, 0, 0x40, h, 0x4005, 12);
    }
    ~B();
};
struct sub_14083e4f0 : B { sub_14083e4f0(); };
sub_14083e4f0::sub_14083e4f0() { vt = g_1410c4570; }
