extern "C" void *g_1410892b0[], *g_141089318[], *g_1410c6248[];
extern "C" void sub_1403ed140(void *);
extern "C" void sub_14084ec50(void *);
struct B0 { void *volatile vt; __forceinline B0() { vt = g_1410892b0; } };
struct B1 : B0 { __forceinline B1() { vt = g_141089318; } };
struct B2 : B1 { __forceinline B2() { vt = g_1410c6248; } };
struct Mem { __int64 v[3]; __forceinline Mem() { sub_1403ed140(this); } ~Mem(); };
struct sub_140842b80 : B2 {
    Mem m;
    sub_140842b80();
};
sub_140842b80::sub_140842b80()
{
    *(void **)((char *)this + 0x20) = 0;
    *(void **)((char *)this + 0x28) = 0;
    *(int *)((char *)this + 0x30) = 0;
    *(void **)((char *)this + 0x50) = 0;
    *(void **)((char *)this + 0x58) = 0;
    *(int *)((char *)this + 0x60) = 0;
    *(void **)((char *)this + 0x68) = 0;
    *(void **)((char *)this + 0x70) = 0;
    sub_14084ec50(this);
}
