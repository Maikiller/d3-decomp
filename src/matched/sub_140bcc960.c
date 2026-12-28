typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef __int64 i64;typedef unsigned __int64 u64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
#include <string.h>
#pragma intrinsic(strlen)
char *sub_140bcc960(char *t,u64 a,u32 b,char *s,u8 f,u64 d,u64 e){AT(u64,t,0)=a;AT(u32,t,8)=b;AT(char*,t,0x10)=s;AT(char*,t,0x18)=s+strlen(s);AT(u64,t,0x3c)=6;AT(u64,t,0x20)=d;AT(u64,t,0x28)=e;AT(u64,t,0x30)=0;AT(u32,t,0x38)=0;AT(u64,t,0x48)=0;AT(u64,t,0x50)=0;AT(u8,t,0x58)=0;AT(u64,t,0x60)=0;AT(u8,t,0x78)=f&1;AT(u8,t,0x79)=0;return t;}
