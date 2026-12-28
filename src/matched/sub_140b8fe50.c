typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
char* sub_140b8fe50(char* a, u64 v){ F(u64,a,0)=v; F(char*,a,8)=a+0x18; F(u32,a,0x10)=0; F(u32,a,0x14)=0x80000008; return a; }
