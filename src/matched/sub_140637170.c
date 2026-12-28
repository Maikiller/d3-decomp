#pragma code_seg(".aux")
struct Ops{void(*d)(void*,void*,void*);}; struct A{Ops*o; char data[8]; __forceinline ~A(){ o->d(data,0,0); } };
#pragma code_seg()
struct sub_140637170{char p[0x18]; A a; ~sub_140637170();};
sub_140637170::~sub_140637170(){}
