extern "C" void sub_1406fc190(void *, const char *, int, int *, int, int, __int64, int, int);
extern "C" volatile __int64 g_141403788;
extern "C" void *g_1410cd778[];
struct B {
    void *vt;
    __forceinline B()
    {
        __int64 h = g_141403788;
        int a[5];
        a[0] = 0x87; a[2] = 0x87; a[3] = 0x87; a[1] = 0x89; a[4] = 0x88;
        sub_1406fc190(this, "Quest", 0x1f, a, 0, 0x120, h, 0x8005, 12);
    }
    ~B();
};
struct sub_14087d560 : B { sub_14087d560(); };
sub_14087d560::sub_14087d560() { vt = g_1410cd778; }
