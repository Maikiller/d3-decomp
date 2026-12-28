extern "C" void sub_140264e30(void*);
struct A { ~A(){ sub_140264e30(this); } char c; };
struct N { void (**vt)(void*,int,int); char buf[8]; ~N(){ (*vt)(buf,0,0); } };
struct X { char p0[8]; N n; char p1[8]; A a; ~X(); };
X::~X(){}
void sub_1409036f0(X* x){ x->~X(); }
