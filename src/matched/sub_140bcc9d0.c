typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef __int64 i64; typedef unsigned __int64 u64;
extern "C" void sub_140bdc560(void*);
struct A_140bcc9d0 { void** p; ~A_140bcc9d0(); };
A_140bcc9d0::~A_140bcc9d0(){ sub_140bdc560(*p); }
