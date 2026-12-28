extern "C" void sub_140175be0(void *);
struct Deleg { void (**vt)(void *, int, int); char ctx[8]; __forceinline ~Deleg() { void (*f)(void *, int, int) = *vt; f(ctx, 0, 0); } };
struct E { __forceinline ~E() {} };
struct S : E { void *data; __int64 len, cap; char buf[0x28]; __forceinline ~S() { if (cap >= 0) sub_140175be0(data); } };
struct sub_14091b1c0 { S s; Deleg d; ~sub_14091b1c0(); };
sub_14091b1c0::~sub_14091b1c0() {}
