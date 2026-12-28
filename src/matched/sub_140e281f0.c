extern "C" void sub_1409a84b0(void*);
struct A { ~A(){ sub_1409a84b0(this); } char c; };
struct N { void (**vt)(void*,int,int); char buf[8]; ~N(){ (*vt)(buf,0,0); } };
struct X { char p0[16]; N n; char p1[8]; A a; ~X(); };
X::~X(){}
void sub_140e281f0(X* x){ x->~X(); }
