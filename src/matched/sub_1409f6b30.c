typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef __int64 i64; typedef unsigned __int64 u64;
extern "C" void sub_1409f2f10();
struct A_1409f6b30 { void* p; ~A_1409f6b30(); };
A_1409f6b30::~A_1409f6b30(){ if(p) sub_1409f2f10(); }
