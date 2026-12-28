extern void *D[];
void G(void*, unsigned __int64);
#pragma code_seg(".aux")
struct B { void *vt; __forceinline ~B(){ vt = D; } };
struct S : B { __forceinline ~S(){} };
#pragma code_seg()
void *sub_1402001a0(S *p, unsigned fl) { p->~S(); if (fl & 1) G(p, 0xd8); return p; }
