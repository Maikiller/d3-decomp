#pragma code_seg(".aux")
struct __declspec(novtable) C { virtual void v(); ~C(); };
struct B : C { virtual void v(); __forceinline ~B() {} };
struct S : B { virtual void v(); ~S(); };
#pragma code_seg()
S::~S() {}
