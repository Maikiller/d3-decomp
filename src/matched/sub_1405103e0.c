extern void *D1[]; extern void *D2[];
void G(void*, unsigned __int64);
void H(void*);
#pragma code_seg(".aux")
struct A { void *vt; __forceinline ~A(){ vt = D2; H(this); } };
struct B : A { __forceinline ~B(){ vt = D1; } };
struct S : B { __forceinline ~S(){} };
#pragma code_seg()
void *sub_1405103e0(S *p, unsigned fl) { p->~S(); if (fl & 1) G(p, 0x1168); return p; }
