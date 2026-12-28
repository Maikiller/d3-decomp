typedef unsigned long long u64;
void sub_140175470(void *, u64);
#pragma code_seg(".x")
struct B { virtual void v(); __forceinline ~B() {} };
struct A : B { virtual void v(); __forceinline ~A() {} };
#pragma code_seg()
void *f(A *s, unsigned int fl) { s->~A(); if (fl & 1) sub_140175470(s, 0x58); return s; }
