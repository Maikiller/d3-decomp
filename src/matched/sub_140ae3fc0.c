typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef __int64 i64; typedef unsigned __int64 u64;
extern "C" void sub_140ad19d0(void*);
struct A_140ae3fc0 { void* p; ~A_140ae3fc0(); };
A_140ae3fc0::~A_140ae3fc0(){ if(p) sub_140ad19d0(p); }
