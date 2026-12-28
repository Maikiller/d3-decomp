void sub_140175be0(void *);
void sub_140851c90(void *) throw();
void sub_1402a2920(void *) throw();
void sub_14017db80(void *) throw();
extern long long g_14166eee0;
extern int g_14166eed8;
#pragma code_seg(".x")
struct N1 { char p[0x18]; __forceinline ~N1() { sub_1402a2920(this); } };
struct M1 { N1 n; };
struct Arr { void *p; long long n; long long cap; __forceinline ~Arr() { if (cap >= 0) { sub_140175be0(p); p = 0; } } };
struct X { char p[0x28]; __forceinline ~X() {} };
#pragma code_seg()
struct N0 { char p[0x28]; ~N0() throw(); };
struct Z { char p[8]; ~Z() throw(); };
struct A { virtual void v(); N0 a; Arr b; M1 c; char pad[8]; Z d; ~A(); };
A::~A() { g_14166eee0 = 0; g_14166eed8++; }
