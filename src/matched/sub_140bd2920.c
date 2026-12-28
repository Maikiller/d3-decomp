typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef __int64 i64;typedef unsigned __int64 u64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
char *sub_140bd2920(char *t){AT(u64,t,0x1c0)=0;AT(u8,t,0x1c8)=0;return t;}
