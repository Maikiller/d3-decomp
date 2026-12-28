#pragma code_seg(".aux")
struct Ops{void(*d)(void*,void*,void*);}; struct A{Ops*o; char data[8]; __forceinline ~A() noexcept(false){ o->d(data,0,0); } };
#pragma code_seg()
struct sub_140638f90{char p[0x10]; A a; ~sub_140638f90() noexcept(false);};
sub_140638f90::~sub_140638f90() noexcept(false){}
