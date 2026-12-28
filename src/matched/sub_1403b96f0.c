typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define P(o,t) (*(t*)((char*)p+(o)))
void sub_1403b96f0(char*p,int a,int b){P(0x1fc,int)=b; P(0x1f8,int)=b; P(0x1f4,int)=a;}
