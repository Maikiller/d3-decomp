typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef __int64 i64; typedef unsigned __int64 u64;
extern "C" int sub_14011fe70(void*);
extern "C" void sub_14013b920(char* s){ *(int*)(s+0x18)=sub_14011fe70(s); }
