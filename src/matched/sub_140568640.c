extern void *D[];
void G(void*, unsigned __int64);
#pragma code_seg(".aux")
struct Z { __forceinline ~Z(){} };
struct B { void *vt; __forceinline ~B(){ vt = D; } };
struct S : B { __forceinline ~S(){} };
#pragma code_seg()
void *sub_140568640(S *p, unsigned fl) { p->~S(); if (fl & 1) G(p, 0x68); return p; }
