extern "C" void *g_1410892b0[], *g_141089318[], *g_14109c308[];
extern "C" void sub_1403ed140(void *);
extern "C" void sub_14072c930(void *);
extern "C" void sub_14074ccb0(void *, void *);
struct B0 { void *volatile vt; __forceinline B0() { vt = g_1410892b0; } };
struct B1 : B0 { __forceinline B1() { vt = g_141089318; } };
struct B2 : B1 { __forceinline B2() { vt = g_14109c308; } };
struct Mem { __int64 v; __forceinline Mem() { sub_1403ed140(this); } ~Mem(); };
struct sub_140748420 : B2 { Mem m; sub_140748420(void *src); };
sub_140748420::sub_140748420(void *src)
{
    sub_14072c930(this);
    sub_14074ccb0(this, src);
}
