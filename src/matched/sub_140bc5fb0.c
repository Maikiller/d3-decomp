typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef __int64 i64;typedef unsigned __int64 u64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
char sub_140bc5fb0(char *t,u32 a,u32 b,u32 c,u64 d){AT(u32,t,8)=a;AT(u32,t,0xc)=b;AT(u32,t,0x10)=c;AT(u64,t,0x18)=d;return 0;}
