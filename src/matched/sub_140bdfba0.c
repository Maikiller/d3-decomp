typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef __int64 i64;typedef unsigned __int64 u64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
u64 sub_140bdfba0(char *t){AT(u8,t,0x178)&=0xfb;return AT(u64,t,0xf0);}
