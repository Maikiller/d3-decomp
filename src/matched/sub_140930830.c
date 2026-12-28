extern "C" void *g_1410892b0[], *g_141089318[], *g_141126c50[];
extern "C" void sub_1403ed140(void *);
extern "C" void sub_1409329f0(void *);
extern "C" void sub_1409315c0(void *, void *);
struct B0 { void *volatile vt; __forceinline B0() { vt = g_1410892b0; } };
struct B1 : B0 { __forceinline B1() { vt = g_141089318; } };
struct B2 : B1 { __forceinline B2() { vt = g_141126c50; } };
struct Mem { __int64 v; __forceinline Mem() { sub_1403ed140(this); } ~Mem(); };
struct sub_140930830 : B2 { Mem m; sub_140930830(void *src); };
sub_140930830::sub_140930830(void *src)
{
    sub_1409329f0(this);
    sub_1409315c0(this, src);
}
