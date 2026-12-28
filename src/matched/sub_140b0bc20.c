typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef __int64 i64; typedef unsigned __int64 u64;
extern "C" void* sub_140b17af0(void*);
extern "C" void sub_140b0bc20(char* s){ *(void**)(s+0x38)=sub_140b17af0(s); }
