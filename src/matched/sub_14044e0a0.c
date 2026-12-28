typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef __int64 i64; typedef unsigned __int64 u64;
extern "C" void sub_14044e4e0(void*,void*);
struct A_14044e0a0 { void* p; ~A_14044e0a0(); };
A_14044e0a0::~A_14044e0a0(){ if(p) sub_14044e4e0(this,p); }
