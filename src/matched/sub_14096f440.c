typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef __int64 i64; typedef unsigned __int64 u64;
extern "C" void* sub_140970b10(void*);
extern "C" void sub_14096f440(char* s){ *(void**)(s+0x20)=sub_140970b10(s); }
