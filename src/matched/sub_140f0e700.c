typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef __int64 i64; typedef unsigned __int64 u64;
extern "C" void* sub_140f0e0d0(void*);
extern "C" void sub_140f0e700(char* s){ *(void**)(s+0x20)=sub_140f0e0d0(s); }
