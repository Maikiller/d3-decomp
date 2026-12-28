typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef __int64 i64;typedef unsigned __int64 u64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
char sub_140bc6890(char *t,u32 a,u32 b,u64 c,u64 d,u64 e,u8 f){AT(u32,t,8)=a;AT(u32,t,0xc)=b;AT(u64,t,0x10)=c;AT(u64,t,0x18)=d;AT(u64,t,0x20)=e;AT(u8,t,0x58)=f;return 0;}
