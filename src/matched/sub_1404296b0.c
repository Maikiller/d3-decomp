typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define P(o,t) (*(t*)((char*)p+(o)))
float sub_1404296b0(char*p){float*a=P(0x1c8,float*); if(!a) return 0.0f; return a[8]/a[9];}
