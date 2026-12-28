typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef __int64 i64; typedef unsigned __int64 u64;
extern "C" void sub_140f42c50(void*);
struct A_140deca40 { void* p; char f; ~A_140deca40(); };
A_140deca40::~A_140deca40(){ if(f) sub_140f42c50(p); }
