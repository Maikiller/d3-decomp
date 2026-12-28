extern "C" void *g_1410892b0[], *g_141089318[], *g_14112aba8[];
extern "C" void sub_1403ed140(void *);
extern "C" void sub_140751ce0(void *);
extern "C" void sub_1409510e0(void *, void *);
struct B0 { void *volatile vt; __forceinline B0() { vt = g_1410892b0; } };
struct B1 : B0 { __forceinline B1() { vt = g_141089318; } };
struct B2 : B1 { __forceinline B2() { vt = g_14112aba8; } };
struct Mem { __int64 v; __forceinline Mem() { sub_1403ed140(this); } ~Mem(); };
struct sub_14094ff50 : B2 { Mem m; sub_14094ff50(void *src); };
sub_14094ff50::sub_14094ff50(void *src)
{
    sub_140751ce0(this);
    sub_1409510e0(this, src);
}
