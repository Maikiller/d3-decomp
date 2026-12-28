typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
u32 sub_140b90050(char* a){ return F(u32,a,0x14)&0x7fffffff; }
