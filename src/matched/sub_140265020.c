void sub_140264c40(void *) throw();
void sub_140218cf0(void *, void *) throw();
void sub_140264b60(void *) throw();
void sub_140264ab0(void *) throw();
#pragma code_seg(".x")
struct N0 { void *p; __forceinline ~N0() { sub_140264ab0(this); } };
struct N1 { void *p; __forceinline ~N1() { sub_140264b60(this); } };
struct N2 { void *p; __forceinline ~N2() { sub_140218cf0(this, p); } };
struct N3 { void *p; __forceinline ~N3() { sub_140264c40(this); } };
struct M0 { N0 n; }; struct M1 { N1 n; }; struct M2a { N2 n; }; struct M2 { M2a n; }; struct M3 { N3 n; };
#pragma code_seg()
struct A { virtual void v(); M0 a; char p0[0x18]; M1 b; char p1[0x18]; M2 c; char p2[0x20]; M3 d; ~A(); };
A::~A() {}
