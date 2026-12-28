typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef __int64 i64; typedef unsigned __int64 u64;
extern "C" __declspec(noreturn) void sub_1405aa480(void*,void*);
extern "C" void sub_1405aa460(char* s,float v){ *(float*)(s+0x44)=v; *(float*)(s+0x40)=v; sub_1405aa480(s,s+0xc); }
