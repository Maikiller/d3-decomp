typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef __int64 i64; typedef unsigned __int64 u64;
extern "C" void sub_140c15900(void*);
struct A_1405dd740 { void* p; char f; ~A_1405dd740(); };
A_1405dd740::~A_1405dd740(){ if(f) sub_140c15900(p); }
