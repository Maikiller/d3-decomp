extern "C" void sub_14051eef0(void*); extern "C" void sub_140173530(void*);
struct C { ~C(){ sub_140173530(this); } char c; };
struct M { char p[0x20]; C c; ~M(){ sub_14051eef0(this); } };
struct X { M m; ~X(); };
X::~X(){}
