extern "C" void *g_1410892b0[], *g_141089318[], *g_1410cc0e0[];
extern "C" void sub_1403ed140(void *);
extern "C" void sub_14087c020(void *);
struct B0 { void *volatile vt; __forceinline B0() { vt = g_1410892b0; } };
struct B1 : B0 { __forceinline B1() { vt = g_141089318; } };
struct B2 : B1 { __forceinline B2() { vt = g_1410cc0e0; } };
struct Mem { __int64 v[3]; __forceinline Mem() { sub_1403ed140(this); } ~Mem(); };
struct sub_140876340 : B2 {
    Mem m;
    sub_140876340();
};
sub_140876340::sub_140876340()
{
    *(void **)((char *)this + 0x50) = 0;
    *(void **)((char *)this + 0x58) = 0;
    *(int *)((char *)this + 0x60) = 0;
    *(void **)((char *)this + 0x80) = 0;
    *(void **)((char *)this + 0x88) = 0;
    *(int *)((char *)this + 0x90) = 0;
    *(void **)((char *)this + 0xb0) = 0;
    *(void **)((char *)this + 0xb8) = 0;
    sub_14087c020(this);
}
