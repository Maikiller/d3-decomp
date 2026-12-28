extern void *D[], *E[], *K[], *M[];
#pragma code_seg(".aux")
struct Z { ~Z(); };
struct A : Z { void *vt; __forceinline A(){ vt = D; } };
struct B : A { __forceinline B(){ vt = E; } };
struct S : B { int a; S(int); };
#pragma code_seg()
S::S(int x) { vt = K; a = x; }
