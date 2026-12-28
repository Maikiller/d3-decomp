#pragma code_seg(".aux")
struct Ops{void(*d)(void*,void*,void*);}; struct A{Ops*o; char data[8]; __forceinline ~A(){ o->d(data,0,0); } };
#pragma code_seg()
struct sub_140dfa3d0{char p[8]; A a; ~sub_140dfa3d0();};
sub_140dfa3d0::~sub_140dfa3d0(){}
