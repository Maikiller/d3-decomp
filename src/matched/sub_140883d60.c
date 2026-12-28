typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef __int64 i64; typedef unsigned __int64 u64;
extern "C" void* sub_1408b1d00(void*);
extern "C" void sub_140883d60(char* s){ *(void**)(s+0x20)=sub_1408b1d00(s); }
