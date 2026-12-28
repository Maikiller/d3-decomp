extern "C" void sub_140963110(void*);
struct A { ~A(){ sub_140963110(this); } char c; };
struct N { void (**vt)(void*,int,int); char buf[8]; ~N(){ (*vt)(buf,0,0); } };
struct X { char p0[8]; N n; char p1[8]; A a; ~X(); };
X::~X(){}
void sub_140dfc530(X* x){ x->~X(); }
