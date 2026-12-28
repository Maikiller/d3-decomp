extern "C" void sub_1402f5a90(void*); extern "C" void sub_14051eef0(void*); extern "C" void sub_140173530(void*);
struct C { ~C(){ sub_140173530(this); } char c; };
struct M { char p[0x20]; C c; ~M(){ sub_14051eef0(this); } };
struct Y { M m; };
struct Zi { ~Zi(){ sub_1402f5a90(this); } char c; };
struct Z { Zi i; };
struct X { char p0[8]; Y y; char p1[0x60-8-sizeof(Y)]; Z z; ~X(); };
X::~X(){}
