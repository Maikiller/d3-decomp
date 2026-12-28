typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef __int64 i64; typedef unsigned __int64 u64;
extern "C" void sub_1407454e0();
struct A_1401bfd80 { void* p; ~A_1401bfd80(); };
A_1401bfd80::~A_1401bfd80(){ if(p) sub_1407454e0(); }
