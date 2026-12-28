extern void *D[], *E[], *K[], *M[];
#pragma code_seg(".aux")
struct Z { __forceinline ~Z(){} };
struct B : Z { void *vt; __forceinline ~B(){ vt = D; } };
struct S : B { ~S(); };
#pragma code_seg()
S::~S() {}
