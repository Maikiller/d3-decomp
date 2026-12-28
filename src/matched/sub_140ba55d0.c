typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef __int64 i64; typedef unsigned __int64 u64;
extern "C" void sub_140bce830(void*);
struct A_140ba55d0 { void** p; ~A_140ba55d0(); };
A_140ba55d0::~A_140ba55d0(){ sub_140bce830(*p); }
