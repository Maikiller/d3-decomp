void operator delete(void *, unsigned __int64);
struct A { char c[0x198-8]; A(); virtual ~A(); };
#pragma code_seg(".x")
A::A() {}
