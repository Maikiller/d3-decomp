extern "C" void *g_1410892b0[], *g_141089318[], *g_141135180[];
extern "C" void sub_1403ed140(void *);
extern "C" void sub_140751ce0(void *);
extern "C" void sub_140995d50(void *, void *);
struct B0 { void *volatile vt; __forceinline B0() { vt = g_1410892b0; } };
struct B1 : B0 { __forceinline B1() { vt = g_141089318; } };
struct B2 : B1 { __forceinline B2() { vt = g_141135180; } };
struct Mem { __int64 v; __forceinline Mem() { sub_1403ed140(this); } ~Mem(); };
struct sub_140991f30 : B2 { Mem m; sub_140991f30(void *src); };
sub_140991f30::sub_140991f30(void *src)
{
    sub_140751ce0(this);
    sub_140995d50(this, src);
}
