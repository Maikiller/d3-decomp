typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef __int64 i64; typedef unsigned __int64 u64;
extern "C" void sub_1401204b0(void*);
struct A_140b21750 { void* p; char f; ~A_140b21750(); };
A_140b21750::~A_140b21750(){ if(f) sub_1401204b0(p); }
