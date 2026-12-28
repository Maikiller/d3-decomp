typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef __int64 i64; typedef unsigned __int64 u64;
extern "C" void* sub_1408f3090(void*);
extern "C" void sub_140815b80(char* s){ *(void**)(s+0x18)=sub_1408f3090(s); }
