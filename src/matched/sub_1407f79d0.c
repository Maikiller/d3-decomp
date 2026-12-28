extern "C" void *g_1410892b0[], *g_141089318[], *g_1410bc848[];
extern "C" void sub_1403ed140(void *);
extern "C" void sub_140807a40(void *);
extern "C" void sub_1407fe2e0(void *, void *);
struct B0 { void *volatile vt; __forceinline B0() { vt = g_1410892b0; } };
struct B1 : B0 { __forceinline B1() { vt = g_141089318; } };
struct B2 : B1 { __forceinline B2() { vt = g_1410bc848; } };
struct Mem { __int64 v; __forceinline Mem() { sub_1403ed140(this); } ~Mem(); };
struct sub_1407f79d0 : B2 { Mem m; sub_1407f79d0(void *src); };
sub_1407f79d0::sub_1407f79d0(void *src)
{
    sub_140807a40(this);
    sub_1407fe2e0(this, src);
}
