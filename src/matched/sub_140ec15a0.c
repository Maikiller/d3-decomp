extern "C" void sub_140175be0(void *);
struct S { void *data; __int64 len, cap; char buf[0x10]; __forceinline ~S() { if (cap >= 0) sub_140175be0(data); } };
struct S2 { void *data; __int64 len, cap; __forceinline ~S2() { if (cap >= 0) sub_140175be0(data); } };
struct B { void *head; S2 a; __forceinline ~B() {} };
struct W { B b; __forceinline ~W() {} };
struct sub_140ec15a0 : W { char g[0x10]; S2 b; ~sub_140ec15a0(); };
sub_140ec15a0::~sub_140ec15a0() {}
