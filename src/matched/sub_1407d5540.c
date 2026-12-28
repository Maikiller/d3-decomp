extern "C" { void sub_1401203f0(void*); void sub_1407d54a0(void*); void sub_140114750(void*); }
struct B{ char p[0x18]; ~B(); };
struct M1{ char p[0x20]; ~M1(){ sub_1407d54a0(this); } };
struct M2{ char p[8]; ~M2(){ sub_1401203f0(this); } };
struct S : B { M1 a; M2 b; ~S(); };
S::~S(){}
