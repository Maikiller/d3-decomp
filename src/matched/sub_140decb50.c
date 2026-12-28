typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef __int64 i64; typedef unsigned __int64 u64;
extern "C" void sub_140f42c10(void*);
struct A_140decb50 { void* p; char f; ~A_140decb50(); };
A_140decb50::~A_140decb50(){ if(f) sub_140f42c10(p); }
