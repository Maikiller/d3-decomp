extern void *D[];
#pragma code_seg(".aux")
struct Z { __forceinline ~Z(){} };
struct MB : Z { void *vt; __forceinline ~MB(){ vt = D; } };
struct Mm : MB { __forceinline ~Mm(){} };
struct B : Z { Mm m0; __forceinline ~B(){} };
struct S : B { char pad[0x98]; Mm m; ~S(); };
#pragma code_seg()
S::~S() {}
