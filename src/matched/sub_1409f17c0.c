void sub_140175470(void *, unsigned long long);
struct I { virtual void del(int) throw(); };
#pragma code_seg(".x")
struct P { I *p; __forceinline ~P() { if (p) p->del(1); } };
struct B { virtual void v(); __forceinline ~B() {} };
struct __declspec(novtable) A : B { P m; __forceinline ~A() {} };
#pragma code_seg()
void *sub_1409f17c0(A *s, unsigned int f) { s->~A(); if (f & 1) sub_140175470(s, 0x18); return s; }
