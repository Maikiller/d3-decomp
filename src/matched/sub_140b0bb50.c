typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef __int64 i64; typedef unsigned __int64 u64;
extern "C" void* sub_140b17a00(void*);
extern "C" void sub_140b0bb50(char* s){ *(void**)(s+0xb0)=sub_140b17a00(s); }
