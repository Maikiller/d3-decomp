extern void *D[], *E[], *K[], *M[];
#pragma code_seg(".aux")
struct Z { ~Z(); };
struct B : Z { void *vt; __forceinline B(){ vt = D; } };
struct S : B { void *a; S(void*); };
#pragma code_seg()
S::S(void *x) { vt = E; a = x; }
