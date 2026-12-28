typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef __int64 i64; typedef unsigned __int64 u64;
extern "C" void* sub_1409301c0(void*);
extern "C" void sub_140931130(char* s){ *(void**)(s+0x50)=sub_1409301c0(s); }
