extern "C" void sub_140175be0(void *);
extern "C" void sub_14017db80(void *);
extern "C" void sub_14020b7b0(void *);
struct S0 { ~S0() { sub_14020b7b0(this); } char d[0x20]; };
struct S1 { S0 s; ~S1() {} };
struct S2 { S1 s; ~S2() {} };
struct S { S2 s; ~S() {} };
struct N { ~N() { sub_14017db80(this); } char d; };
struct M { char d[0x28]; N n; ~M() {} };
struct V { void *p; char q[0x8]; __int64 n; ~V() { if (n >= 0) sub_140175be0(p); } };
struct X : S { M m; char pad[0x1f]; V v; ~X(); };
X::~X() {}
void sub_1402da220(X *p) { p->~X(); }
