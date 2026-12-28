typedef unsigned long long u64;
extern void (*imp_140fc16f0)(void *);
#pragma code_seg(".x")
struct B { virtual void v(); __forceinline ~B() {} };
#pragma code_seg()
struct A : B { virtual void v(); char p0[0x18]; void (*cb)(void); char p1[0x50]; void *h; ~A(); };
A::~A() { if (h) { if (cb) cb(); imp_140fc16f0(h); h = 0; } }
