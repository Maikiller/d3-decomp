extern "C" void *g_1410892b0[], *g_141089318[], *g_141131918[];
extern "C" void sub_1403ed140(void *);
extern "C" void sub_140982b90(void *);
extern "C" void sub_14097f070(void *, void *);
struct B0 { void *volatile vt; __forceinline B0() { vt = g_1410892b0; } };
struct B1 : B0 { __forceinline B1() { vt = g_141089318; } };
struct B2 : B1 { __forceinline B2() { vt = g_141131918; } };
struct Mem { __int64 v; __forceinline Mem() { sub_1403ed140(this); } ~Mem(); };
struct sub_14097cb50 : B2 { Mem m; sub_14097cb50(void *src); };
sub_14097cb50::sub_14097cb50(void *src)
{
    sub_140982b90(this);
    sub_14097f070(this, src);
}
