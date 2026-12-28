extern "C" void *g_1410892b0[], *g_141089318[], *g_1410bfdc8[];
extern "C" void sub_1403ed140(void *);
extern "C" void sub_1407c2950(void *);
extern "C" void sub_14081af20(void *, void *);
struct B0 { void *volatile vt; __forceinline B0() { vt = g_1410892b0; } };
struct B1 : B0 { __forceinline B1() { vt = g_141089318; } };
struct B2 : B1 { __forceinline B2() { vt = g_1410bfdc8; } };
struct Mem { __int64 v; __forceinline Mem() { sub_1403ed140(this); } ~Mem(); };
struct sub_14080f320 : B2 { Mem m; sub_14080f320(void *src); };
sub_14080f320::sub_14080f320(void *src)
{
    sub_1407c2950(this);
    sub_14081af20(this, src);
}
