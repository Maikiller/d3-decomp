void sub_140175be0(void *);
void sub_14055ca30(void *);
void sub_14017db80(void *);
struct M { char p[0x18]; ~M() { } };
struct N { char p[0x18]; ~N() throw(); };
#pragma code_seg(".x")
struct Arr { void *p; long long n; long long cap; __forceinline ~Arr() { if (cap >= 0) { sub_140175be0(p); p = 0; } } };
#pragma code_seg()
struct A { virtual void v(); char pad[0xc48]; N x; N y; char pad2[0x10]; Arr a; ~A(); };
A::~A() { sub_14055ca30(this); }
