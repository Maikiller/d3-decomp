extern "C" void sub_140f17e20(void*);
struct A { ~A(){ sub_140f17e20(this); } char c; };
struct N { void (**vt)(void*,int,int); char buf[8]; ~N(){ (*vt)(buf,0,0); } };
struct X { char p0[8]; N n; char p1[8]; A a; ~X(); };
X::~X(){}
void sub_140e02ed0(X* x){ x->~X(); }
