typedef long long i64;
void sub_140175be0(void *);
void sub_140540b90(void *);
#pragma code_seg(".x")
struct Arr { void *p; i64 n; i64 cap; __forceinline ~Arr() { if (cap >= 0) { sub_140175be0(p); p = 0; } } };
#pragma code_seg()
struct A { virtual void v(); char pad[0xc90 - 8]; Arr a; ~A(); };
A::~A() { sub_140540b90(this); }
