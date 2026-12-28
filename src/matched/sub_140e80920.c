extern void *E[];
#pragma code_seg(".aux")
struct Z { __forceinline ~Z(){} };
struct B : Z { void *vt; __forceinline ~B(){ vt = E; } };
struct M : B { __forceinline ~M(){} };
struct S { char p[0x10]; M m; ~S(); };
#pragma code_seg()
S::~S() {}
