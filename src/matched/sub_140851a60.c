extern "C" void *g_1410892b0[], *g_141089318[], *g_1410c7ce0[];
extern "C" void sub_1403ed140(void *);
extern "C" void sub_1407f2570(void *);
extern "C" void sub_1408575e0(void *, void *);
struct B0 { void *volatile vt; __forceinline B0() { vt = g_1410892b0; } };
struct B1 : B0 { __forceinline B1() { vt = g_141089318; } };
struct B2 : B1 { __forceinline B2() { vt = g_1410c7ce0; } };
struct Mem { __int64 v; __forceinline Mem() { sub_1403ed140(this); } ~Mem(); };
struct sub_140851a60 : B2 { Mem m; sub_140851a60(void *src); };
sub_140851a60::sub_140851a60(void *src)
{
    sub_1407f2570(this);
    sub_1408575e0(this, src);
}
