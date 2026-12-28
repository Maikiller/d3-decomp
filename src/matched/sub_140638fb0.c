#pragma code_seg(".aux")
struct Ops{void(*d)(void*,void*,void*);}; struct A{Ops*o; char data[8]; __forceinline ~A() noexcept(false){ o->d(data,0,0); } };
#pragma code_seg()
struct sub_140638fb0{char p[0x18]; A a; ~sub_140638fb0() noexcept(false);};
sub_140638fb0::~sub_140638fb0() noexcept(false){}
