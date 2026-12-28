void sub_140175470(void *, unsigned long long);
void sub_140175be0(void *) throw();
struct N { void *a; N *r; N *l; };
void sub_1402c3ff0(void *, N *) throw();
#pragma code_seg(".x")
struct Tree { N *root; __forceinline ~Tree() { N *n = root; while (n) { sub_1402c3ff0(this, n->r); N *next = n->l; sub_140175be0(n); n = next; } } };
struct W { Tree t; };
struct B { virtual void v(); __forceinline ~B() {} };
struct __declspec(novtable) A : B { void *x; W m; __forceinline ~A() {} };
#pragma code_seg()
void *sub_1405d5420(A *s, unsigned int f) { s->~A(); if (f & 1) sub_140175470(s, 0x2a0); return s; }
