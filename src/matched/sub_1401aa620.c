extern void *D[], *E[], *K[], *M[];
void G(void*, unsigned __int64);
#pragma code_seg(".aux")
struct Z { __forceinline ~Z(){} };
struct B { void *vt; __forceinline ~B(){ vt = D; } };
struct S : B { __forceinline ~S(){} };
#pragma code_seg()
void *f(S *p, unsigned fl) { p->~S(); if (fl & 1) G(p, 16); return p; }
