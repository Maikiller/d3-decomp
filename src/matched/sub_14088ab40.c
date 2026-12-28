extern "C" void *g_1410892b0[], *g_141089318[], *g_1410d6f38[];
extern "C" void sub_1403ed140(void *);
extern "C" void sub_140899fd0(void *);
extern "C" void sub_14088fa40(void *, void *);
struct B0 { void *volatile vt; __forceinline B0() { vt = g_1410892b0; } };
struct B1 : B0 { __forceinline B1() { vt = g_141089318; } };
struct B2 : B1 { __forceinline B2() { vt = g_1410d6f38; } };
struct Mem { __int64 v; __forceinline Mem() { sub_1403ed140(this); } ~Mem(); };
struct sub_14088ab40 : B2 { Mem m; sub_14088ab40(void *src); };
sub_14088ab40::sub_14088ab40(void *src)
{
    sub_140899fd0(this);
    sub_14088fa40(this, src);
}
