struct M { ~M(); char c[8]; };
struct __declspec(code_seg(".x")) C { __forceinline ~C() {} virtual void k(); };
struct __declspec(code_seg(".x")) B : C { __forceinline ~B() {} virtual void k(); };
struct A : B { char pad[0x168]; M m; ~A(); virtual void k(); };
A::~A() {}
