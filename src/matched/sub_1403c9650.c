typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define P(o,t) (*(t*)((char*)p+(o)))
void sub_1403c9650(char*p,int*s){P(0xdc,int)=s[0]; P(0xe0,int)=s[1]; P(0xe4,int)=s[2]; P(0xe8,int)=s[3]; P(0xec,int)=s[4]; P(0xf0,int)=s[5]; P(0xf4,int)=s[6]; P(0xf8,int)=s[7]; P(0xfc,int)=s[8]; P(0x100,int)=s[9]; P(0x104,int)=s[10]; }
