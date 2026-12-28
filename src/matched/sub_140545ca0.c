struct __declspec(code_seg(".zzz")) N { ~N(); };
struct __declspec(code_seg(".zzz")) A0 { char a[0x98]; N n; __forceinline ~A0() {} };
struct __declspec(code_seg(".zzz")) M { A0 b; __forceinline ~M() {} };
struct B { virtual void f(); M m; ~B(); };
B::~B() {}
