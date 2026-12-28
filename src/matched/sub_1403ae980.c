typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define P(o,t) (*(t*)((char*)p+(o)))
int sub_1403ae980(char*p){return (P(0x244,u32)&0x8001c)!=0;}
