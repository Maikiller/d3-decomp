void sub_140563b40(void *) throw();
void sub_14026d870(void *) throw();
#pragma code_seg(".x")
struct N1 { char p[0x58]; __forceinline ~N1() { sub_140563b40(this); } };
struct N2 { char p[8]; __forceinline ~N2() { sub_14026d870(this); } };
struct M1 { N1 n; };
struct M2 { N2 n; };
#pragma code_seg()
struct A { virtual void v(); M1 a; M2 b; ~A(); };
A::~A() {}
