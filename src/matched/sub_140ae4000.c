extern "C" void sub_140175be0(void *);
struct A0 { void *data; __int64 a, cap; __forceinline ~A0() { if (cap >= 0) sub_140175be0(data); } };
struct A1 { void *data; __int64 a, cap; __forceinline ~A1() { if (cap >= 0) sub_140175be0(data); } };
struct sub_140ae4000 { A0 x; char g[0x28 - 0x18]; A1 y; ~sub_140ae4000(); };
sub_140ae4000::~sub_140ae4000() {}
