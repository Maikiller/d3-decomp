typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef __int64 i64; typedef unsigned __int64 u64;
extern "C" void sub_140b6c5e0(void*,void*);
struct A_140b6c4b0 { void* p; ~A_140b6c4b0(); };
A_140b6c4b0::~A_140b6c4b0(){ if(p) sub_140b6c5e0(this,p); }
