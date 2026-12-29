extern "C" char g_1410892b0[], g_141089318[], g_1410c0e08[];
extern "C" void sub_1403ed140(void *);
extern "C" void sub_140827cc0(void *);
struct B0 { void *volatile vt; __forceinline B0() { vt = g_1410892b0; } };
struct B1 : B0 { __forceinline B1() { vt = g_141089318; } };
struct B2 : B1 { __forceinline B2() { vt = g_1410c0e08; } };
struct Mem { char d[0x70]; __forceinline Mem() { sub_1403ed140(this); } ~Mem(); };
struct sub_14080e860 : B2 { Mem m; __int64 a; __int64 b; int c; sub_14080e860(); };
sub_14080e860::sub_14080e860() : a(0), b(0), c(0) { sub_140827cc0(this); }
