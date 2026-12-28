typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define P(o,t) (*(t*)((char*)p+(o)))
void sub_1403c0d30(char*p,int b){P(0xc8c,u32)= b ? (P(0xc8c,u32)|0x10) : (P(0xc8c,u32)&~0x10);}
