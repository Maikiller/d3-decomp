extern "C" void sub_1402df8e0(void*); extern "C" void sub_14051edf0(void*); extern "C" void sub_140173530(void*);
struct C { ~C(){ sub_140173530(this); } char c; };
struct M { char p[0x20]; C c; ~M(){ sub_14051edf0(this); } };
struct Y { M m; };
struct Zi { ~Zi(){ sub_1402df8e0(this); } char c; };
struct Z { Zi i; };
struct X { char p0[8]; Y y; char p1[0x60-8-sizeof(Y)]; Z z; ~X(); };
X::~X(){}
