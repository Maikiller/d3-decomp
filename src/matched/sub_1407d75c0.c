extern "C" void sub_1406fc190(void *, const char *, int, int *, int, int, __int64, int, int);
extern "C" volatile __int64 g_1414012b0;
extern "C" void *g_1410ba950[];
struct B {
    void *vt;
    __forceinline B()
    {
        __int64 h = g_1414012b0;
        int a[5];
        a[0] = 0x39; a[2] = 0x39; a[3] = 0x39; a[1] = 0x3b; a[4] = 0x3a;
        sub_1406fc190(this, "Observer", 0x1a, a, 0, 0x5c, h, 0x2005, 12);
    }
    ~B();
};
struct sub_1407d75c0 : B { sub_1407d75c0(); };
sub_1407d75c0::sub_1407d75c0() { vt = g_1410ba950; }
