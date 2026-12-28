typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef __int64 i64; typedef unsigned __int64 u64;
extern "C" void* sub_140b17a60(void*);
extern "C" void sub_140b0bc00(char* s){ *(void**)(s+0x30)=sub_140b17a60(s); }
