extern void *D[];
void G(void*, unsigned __int64);
void H(void*);
#pragma code_seg(".aux")
struct B { void *vt; __forceinline ~B(){ vt = D; H(this); } };
struct S : B { __forceinline ~S(){} };
#pragma code_seg()
void *sub_14035b140(S *p, unsigned fl) { p->~S(); if (fl & 1) G(p, 0x12118); return p; }
