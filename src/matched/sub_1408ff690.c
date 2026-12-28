typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef __int64 i64; typedef unsigned __int64 u64;
extern "C" void sub_140175be0(void*);
struct A_1408ff690 { void* p; ~A_1408ff690(); };
A_1408ff690::~A_1408ff690(){ if(p) sub_140175be0(p); }
