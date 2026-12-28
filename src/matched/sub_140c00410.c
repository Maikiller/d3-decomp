typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef __int64 i64; typedef unsigned __int64 u64;
extern "C" void sub_140c00c70(void*);
struct A_140c00410 { void* p; char f; ~A_140c00410(); };
A_140c00410::~A_140c00410(){ if(f) sub_140c00c70(p); }
