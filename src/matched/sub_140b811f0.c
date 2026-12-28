typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
char* sub_140b811f0(char* a){ F(u64,a,8)=0; F(u64,a,0x10)=0; F(u32,a,0x31)=0; F(u16,a,0x35)=0; F(u8,a,0x37)=0; F(u64,a,0)=0; F(u64,a,0x18)=0; F(u64,a,0x20)=0; F(u64,a,0x28)=0; F(u8,a,0x30)=0; return a; }
