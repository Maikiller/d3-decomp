#pragma code_seg(".aux")
struct Ops{void(*d)(void*,void*,void*);}; struct A{Ops*o; char data[8]; __forceinline ~A(){ o->d(data,0,0); } };
#pragma code_seg()
struct sub_1402c11f0{char p[8]; A a; ~sub_1402c11f0();};
sub_1402c11f0::~sub_1402c11f0(){}
