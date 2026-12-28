typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef __int64 i64; typedef unsigned __int64 u64;
extern "C" void sub_140ecea40(void*,void*);
struct A_140ece760 { void* p; ~A_140ece760(); };
A_140ece760::~A_140ece760(){ if(p) sub_140ecea40(this,p); }
