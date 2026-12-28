typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef __int64 i64; typedef unsigned __int64 u64;
extern "C" void sub_140b98830(void*);
struct A_140b7a2e0 { void** p; ~A_140b7a2e0(); };
A_140b7a2e0::~A_140b7a2e0(){ sub_140b98830(*p); }
