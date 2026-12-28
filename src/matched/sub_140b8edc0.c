typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
u8 sub_140b8edc0(char* a){ return F(u8,F(char*,a,0x10),0x908) && F(u8,a,0x79); }
