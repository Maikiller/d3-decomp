void sub_14017db80(void *) throw();
#pragma code_seg(".x")
struct N { char p[0x20]; __forceinline ~N() { sub_14017db80(this); } };
struct M : N { __forceinline ~M() {} };
struct S { char p0[0x18]; M x; M y; };
#pragma code_seg()
struct A { virtual void v(); char pad[0x210]; S s; ~A(); };
A::~A() {}
