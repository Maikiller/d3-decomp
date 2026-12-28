typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef __int64 i64; typedef unsigned __int64 u64;
extern "C" void* sub_140881880(void*);
extern "C" void sub_140880250(char* s){ *(void**)(s+0x18)=sub_140881880(s); }
